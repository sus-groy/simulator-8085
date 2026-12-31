#include "ops/logic.h"
#include "util.h"

void ana(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        ani(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a &= st->slots[reg];
    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, true);
    update_flag(st, FLAG_CY, false);
}

void ora(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        ori(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a |= st->slots[reg];

    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, false);
    update_flag(st, FLAG_CY, false);
}

void xra(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        xri(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a ^= st->slots[reg];

    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, false);
    update_flag(st, FLAG_CY, false);
}

void ani(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a &= val;
    
    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, true);
    update_flag(st, FLAG_CY, false);
}

void ori(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a |= val;
    
    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, false);
    update_flag(st, FLAG_CY, false);
}

void xri(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a ^= val;
    
    update_flag(st, FLAG_P, is_even_parity(st->a));
    update_flag(st, FLAG_S, is_minus(st->a));
    update_flag(st, FLAG_Z, is_zero(st->a));

    update_flag(st, FLAG_AC, false);
    update_flag(st, FLAG_CY, false);
}

void cma(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = ~st->a;
}

void stc(VM *vm) {
    update_flag(&vm->cpu.regs, FLAG_CY, true);
}

void cmc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    update_flag(st, FLAG_CY, !get_flag(st, FLAG_CY));
}

void cmp(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        uint8_t val = vm->mem[get_hl(st)];
        cpi(vm, val);
        return;
    }

    update_flag(st, FLAG_CY, st->a < st->slots[reg]);
    update_flag(st, FLAG_Z, st->a == st->slots[reg]);
}

void cpi(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    update_flag(st, FLAG_CY, st->a < val);
    update_flag(st, FLAG_Z, st->a == val);
}

void ral(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t prev_cy = (uint8_t) get_flag(st, FLAG_CY);
    uint8_t set_cy = val >> 7;
    update_flag(st, FLAG_CY, (bool) set_cy);
    st->a = (val << 1) | prev_cy;
}

void rar(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t prev_cy = (uint8_t) get_flag(st, FLAG_CY);
    uint8_t set_cy = val << 7;
    update_flag(st, FLAG_CY, (bool) set_cy);
    st->a = (val >> 1) | (prev_cy << 7);
}

void rlc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t set_cy = val >> 7;
    update_flag(st, FLAG_CY, (bool) set_cy);
    vm->cpu.regs.a = (val >> 7) | (val << 1);
}

void rrc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t set_cy = val << 7;
    update_flag(st, FLAG_CY, (bool) set_cy);
    vm->cpu.regs.a = (val << 7) | (val >> 1);
}
