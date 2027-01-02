#include <executor/vm.h>
#include <executor/cpu/cpu.h>
#include <executor/bus.h>
#include <util.h>

// TODO: clean up this code

static uint16_t resolve_addr(const CPU *cpu) {
    const Registers *r = &cpu->regs;
    switch (cpu->internal.addr_src) {
        case A_PC: return r->pc;
        case A_SP: return r->sp;
        case A_HL: return get_hl(r);
        case A_BC: return get_bc(r);
        case A_DE: return get_de(r);
        case A_WZ: return cpu->internal.w << 8 | cpu->internal.z;
    }
    return 0; // unreachable
}

static void drive_addr(VM *vm) {
    uint16_t addr = resolve_addr(&vm->cpu);
    vm->bus.ctrl.ale = true;
    vm->bus.chan.a_hi = addr >> 8;
    vm->bus.chan.ad_lo = addr & 0xFF;
}

static bool advance_t_state(CPU *c) {
    TState next = T1;   // T1 = cycle over

    switch (c->timing.t_state) {
        case T1: next = T2; break;
        case T2: next = T3; break;
        case T3: if (c->timing.cycle == MC_OPCODE_FETCH) next = T4; break;
        case T4: break; // long fetch later
        case T5: next = T6; break;
        case T6: break;
    }

    c->timing.t_state = next;
    return next == T1; // end of this cycle
}

static MachineCycle next_cycle(CPU *cpu) {
    uint8_t op = cpu->internal.ir;
    // first 2 bits are deterministic, so to speak, we'll break it via quadrant
    // and then 3 bits each
    uint8_t quad = op >> 6, y = (op >> 3) & 7, z = op & 7;
    uint8_t m = cpu->timing.m_index; // 0 is opcode fetch, just ended

    // quads:
    // 00 is control, 16 bit ops and immediate moves
    // 01 is MOV d, s; basically 8 bit move ops, except 0x76 is HLT
    // 10 is ALU ops (8 bit)
    // 11 is branching, stack related ops and immediate ALU

    switch (quad) {
        case 1:
            if (op == 0x76) { TODO("handle HLT"); break; }
            if (m == 0 && y == REG_M) {
                cpu->internal.addr_src = A_HL;
                cpu->internal.temp = cpu->regs.slots[z];
                return MC_MEM_WRITE;
            }
            if (m == 0 && z == REG_M) {
                cpu->internal.addr_src = A_HL;
                return MC_MEM_READ;
            }

            if (m == 0) cpu->regs.slots[y] = cpu->regs.slots[z];
            else if (z == REG_M) cpu->regs.slots[y] = cpu->internal.temp;

            break;
    }

    return MC_OPCODE_FETCH; // no early returns or nothing matched
}

static void opcode_fetch(VM *vm) {
    Bus *bus = &vm->bus;

    switch (vm->cpu.timing.t_state) {
        case T1: 
            drive_addr(vm);
            bus_set_status(bus, BUS_OPCODE_FETCH);
            break;
        case T2:
            bus->ctrl.ale = false;
            bus->ctrl.rd_n = false;
            vm->cpu.regs.pc++;
            break;
        case T3:
            vm->cpu.internal.ir = bus->chan.data;
            bus->ctrl.rd_n = true;
            break;
        case T4: break;
        case T5: case T6: TODO("long fetch later");
    }
}

void tick(VM *vm) {
    TODO("add cycles");

    board_tick(vm);
    if (!advance_t_state(&vm->cpu)) 
        return; // this cycle isn't completed

    MachineCycle cy = next_cycle(&vm->cpu);
    vm->cpu.timing.cycle = cy;
    if (cy == MC_OPCODE_FETCH) {
        vm->cpu.timing.m_index = 0;
        vm->cpu.internal.addr_src = A_PC;
    } else
        vm->cpu.timing.m_index++;
}
