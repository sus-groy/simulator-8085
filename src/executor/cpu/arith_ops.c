#include "cpu/arith_ops.h"

uint8_t resolve_register(const char reg_str) {
    switch (reg_str) {
        case 'A': return REG_A;
        case 'B': return REG_B;
        case 'C': return REG_C;
        case 'D': return REG_D;
        case 'E': return REG_E;
        case 'H': return REG_H;
        case 'L': return REG_L;
        case 'M': return REG_M;
        default: return 255;
    }
}

void ana(VM *vm, const char reg) {
    uint8_t reg_ind = resolve_register(reg);
    Registers *st = &vm->cpu.regs;

    if (reg_ind == REG_M) ani(vm, vm->mem[get_hl(st)]);
    else st->a &= st->slots[reg_ind];
}

void ora(VM *vm, const char reg) {
    uint8_t reg_ind = resolve_register(reg);
    Registers *st = &vm->cpu.regs;

    if (reg_ind == REG_M) ori(vm, vm->mem[get_hl(st)]);
    else st->a |= st->slots[reg_ind];
}

void xra(VM *vm, const char reg) {
    uint8_t reg_ind = resolve_register(reg);
    Registers *st = &vm->cpu.regs;

    if (reg_ind == REG_M) xri(vm, vm->mem[get_hl(st)]);
    else st->a ^= st->slots[reg_ind];
}

void ani(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a &= val;
}

void ori(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a |= val;
}

void xri(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a ^= val;
}

void cma(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = ~st->a;
}