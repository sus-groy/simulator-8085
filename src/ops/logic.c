#include "ops/logic.h"
#include "util.h"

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

void ana(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) ani(vm, vm->mem[get_hl(st)]);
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
    if (reg == REG_M) ori(vm, vm->mem[get_hl(st)]);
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
    if (reg == REG_M) xri(vm, vm->mem[get_hl(st)]);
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