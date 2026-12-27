#include "ops/logic.h"
#include "util.h"

void ana(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        ani(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a &= st->slots[reg];

    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    set_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void ora(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        ori(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a |= st->slots[reg];

    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    clear_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void xra(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        xri(vm, vm->mem[get_hl(st)]);
        return;
    }
    else st->a ^= st->slots[reg];

    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    clear_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void ani(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a &= val;
    
    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    set_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void ori(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a |= val;
    
    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    clear_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void xri(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    st->a ^= val;
    
    if (is_even_parity(st->a)) set_flag(st, FLAG_P);
    else clear_flag(st, FLAG_P);
    if (is_minus(st->a)) set_flag(st, FLAG_S);
    else clear_flag(st, FLAG_S);

    clear_flag(st, FLAG_AC);
    clear_flag(st, FLAG_CY);
}

void cma(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = ~st->a;
}

void stc(VM *vm) {
    set_flag(&vm->cpu.regs, FLAG_CY);
}

void cmc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    if (get_flag(st, FLAG_CY)) clear_flag(st, FLAG_CY);
    else set_flag(st, FLAG_CY);
}

void cmp(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        uint8_t val = vm->mem[get_hl(st)];
        cpi(vm, val);
        return;
    }
    if (st->a < st->slots[reg]) set_flag(st, FLAG_CY);
    else clear_flag(st, FLAG_CY);
    if (st->a == st->slots[reg]) set_flag(st, FLAG_Z);
    else clear_flag(st, FLAG_Z);
}

void cpi(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    if (st->a < val) set_flag(st, FLAG_CY);
    else clear_flag(st, FLAG_CY);
    if (st->a == val) set_flag(st, FLAG_Z);
    else clear_flag(st, FLAG_Z);
}

void ral(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t prev_cy = get_flag(st, FLAG_CY);
    if (val >> 7) set_flag(st, FLAG_CY);
    else clear_flag(st, FLAG_CY);
    st->a = (val << 1)  | prev_cy;
}

void rar(VM *vm) {
    Registers *st = &vm->cpu.regs;
    uint8_t val = st->a;
    uint8_t prev_cy = get_flag(st, FLAG_CY);
    if (val << 7) set_flag(st, FLAG_CY);
    else clear_flag(st, FLAG_CY);
    st->a = (val >> 1)  | (prev_cy << 7);
}

void rlc(VM *vm) {
    uint8_t val = vm->cpu.regs.a;
    vm->cpu.regs.a = (val >> 7) | (val << 1);
}

void rrc(VM *vm) {
    uint8_t val = vm->cpu.regs.a;
    vm->cpu.regs.a = (val << 7) | (val >> 1);
}