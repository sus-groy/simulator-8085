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

// Takes 2 uint8 values, returns a uint16 value where the least significant
// byte contains the result, the 8th bit is the status of FLAG_AC, and
// the 9th bit is the status of FLAG_CY
uint16_t sub_flags(uint8_t a, uint8_t b) {
    // _lsn: least significant nibble, _msn: most significant nibble
    uint8_t a_lsn = a & 0x0F;
    uint8_t a_msn = (a & 0xF0) >> 4;
    uint8_t b_lsn = b & 0x0F;
    uint8_t b_msn = (b & 0xF0) >> 4;

    uint8_t res_lsn = a_lsn - b_lsn;
    uint8_t aux_borrow = res_lsn > 0x0F;
    uint8_t res_msn = a_msn - b_msn - aux_borrow;
    uint8_t borrow = res_msn > 0x0F;
    uint8_t res = (0x0F & res_lsn) | (res_msn << 4);
    uint16_t res_with_flags = res | (aux_borrow << 8) | (borrow << 9);
    return res_with_flags;
}

void cmp(VM *vm, const RegisterType reg) {
    Registers *st = &vm->cpu.regs;
    if (reg == REG_M) {
        uint8_t val = vm->mem[get_hl(st)];
        cpi(vm, val);
        return;
    }

    uint16_t res_flags = sub_flags(st->a, st->slots[reg]);
    uint8_t res = (uint8_t) res_flags;
    bool set_cy = (res_flags & 0x0200) == 0x0200;
    bool set_ac = (res_flags & 0x0100) == 0x0100;

    update_flag(st, FLAG_CY, set_cy);
    update_flag(st, FLAG_AC, set_ac);
    update_flag(st, FLAG_Z, is_zero(res));
    update_flag(st, FLAG_S, is_minus(res));
    update_flag(st, FLAG_P, is_even_parity(res));
}

void cpi(VM *vm, uint8_t val) {
    Registers *st = &vm->cpu.regs;
    
    uint16_t res_flags = sub_flags(st->a, val);
    uint8_t res = (uint8_t) res_flags;
    bool set_cy = (res_flags & 0x0200) == 0x0200;
    bool set_ac = (res_flags & 0x0100) == 0x0100;

    update_flag(st, FLAG_CY, set_cy);
    update_flag(st, FLAG_AC, set_ac);
    update_flag(st, FLAG_Z, is_zero(res));
    update_flag(st, FLAG_S, is_minus(res));
    update_flag(st, FLAG_P, is_even_parity(res));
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
