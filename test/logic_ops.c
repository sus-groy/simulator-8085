#include <stdio.h>
#include <stdint.h>
#include "ops/logic.h"
#include "executor/vm.h"
#include "executor/cpu/registers.h"

int test_ori(VM *vm) {
    vm->cpu.regs.a = 0x40;
    ori(vm, 0x04);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x44;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ori): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 1) {
        fprintf(stderr, "[ERROR] (test_ori): Expected FLAG_P = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 0) {
        fprintf(stderr, "[ERROR] (test_ori): Expected FLAG_S = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ori): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;

}
int test_ora_r(VM *vm) {
    vm->cpu.regs.a = 0x23;
    vm->cpu.regs.b = 0x34;
    ora(vm, REG_B);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x37;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ora_r): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 0) {
        fprintf(stderr, "[ERROR] (test_ora_r): Expected FLAG_P = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 0) {
        fprintf(stderr, "[ERROR] (test_ora_r): Expected FLAG_S = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ora_r): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}
int test_ora_m(VM *vm) {
    vm->cpu.regs.a = 0x12;
    set_hl(&vm->cpu.regs, 0xC102);
    vm->mem[0xC102] = 0x43;
    ora(vm, REG_M);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x53;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ora_m): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 1) {
        fprintf(stderr, "[ERROR] (test_ora_m): Expected FLAG_P = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 0) {
        fprintf(stderr, "[ERROR] (test_ora_m): Expected FLAG_S = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ora_m): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}

int test_ani(VM *vm) {
    vm->cpu.regs.a = 0xDA;
    ani(vm, 0xA4);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x80;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ani): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 0) {
        fprintf(stderr, "[ERROR] (test_ani): Expected FLAG_P = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 1) {
        fprintf(stderr, "[ERROR] (test_ani): Expected FLAG_S = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ani): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}
int test_ana_r(VM *vm) {
    vm->cpu.regs.a = 0x1B;
    vm->cpu.regs.b = 0xAD;
    ana(vm, REG_B);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x09;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ana_r): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 1) {
        fprintf(stderr, "[ERROR] (test_ana_r): Expected FLAG_P = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 0) {
        fprintf(stderr, "[ERROR] (test_ana_r): Expected FLAG_S = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ana_r): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}
int test_ana_m(VM *vm) {
    vm->cpu.regs.a = 0xD6;
    set_hl(&vm->cpu.regs, 0xC003);
    vm->mem[0xC003] = 0x9D;
    ana(vm, REG_M);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x94;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_ana_m): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 0) {
        fprintf(stderr, "[ERROR] (test_ana_m): Expected FLAG_P = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 1) {
        fprintf(stderr, "[ERROR] (test_ana_m): Expected FLAG_S = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_ana_m): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}

int test_xri(VM *vm) {
    vm->cpu.regs.a = 0x24;
    xri(vm, 0x91);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0xB5;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_xri): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 0) {
        fprintf(stderr, "[ERROR] (test_xri): Expected FLAG_P = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 1) {
        fprintf(stderr, "[ERROR] (test_xri): Expected FLAG_S = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_xri): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}
int test_xra_r(VM *vm) {
    vm->cpu.regs.a = 0x89;
    vm->cpu.regs.b = 0x09;
    xra(vm, REG_B);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0x80;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_xra_r): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 0) {
        fprintf(stderr, "[ERROR] (test_xra_r): Expected FLAG_P = 0\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 1) {
        fprintf(stderr, "[ERROR] (test_xra_r): Expected FLAG_S = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_xra_r): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}
int test_xra_m(VM *vm) {
    vm->cpu.regs.a = 0x44;
    set_hl(&vm->cpu.regs, 0xC200);
    vm->mem[0xC200] = 0xF9;
    xra(vm, REG_M);
    uint8_t res = vm->cpu.regs.a;
    int expected = 0xBD;
    if (res != expected) {
        fprintf(stderr, "[ERROR] (test_xra_m): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_P) != 1) {
        fprintf(stderr, "[ERROR] (test_xra_m): Expected FLAG_P = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_S) != 1) {
        fprintf(stderr, "[ERROR] (test_xra_m): Expected FLAG_S = 1\n");
        return 1;
    }
    if (get_flag(&vm->cpu.regs, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_xra_m): Expected FLAG_Z = 0\n");
        return 1;
    }
    return 0;
}

int test_cma(VM *vm) {
    vm->cpu.regs.a = 0x7a;
    cma(vm);
    int res = vm->cpu.regs.a, expected = 0x85;
    if (res == expected) return 0;
    else {
        fprintf(stderr, "[ERROR] (test_cma): Expected %02x, got %02x\n", expected, res);
        return 1;
    }
}

int test_stc(VM *vm) {
    stc(vm);
    if (get_flag(&vm->cpu.regs, FLAG_CY) != 1) {
        fprintf(stderr, "[ERROR] (test_stc): Expected FLAG_CY = 1");
        return 1;
    }
    return 0;
}

int test_cmc(VM *vm) {
    cmc(vm);
    if (get_flag(&vm->cpu.regs, FLAG_CY) != 1) {
        fprintf(stderr, "[ERROR] (test_cmc): Expected FLAG_CY = 1");
        return 1;
    }
    cmc(vm);
    if (get_flag(&vm->cpu.regs, FLAG_CY) != 0) {
        fprintf(stderr, "[ERROR] (test_cmc): Expected FLAG_CY = 0");
        return 1;
    }
    return 0;
}

int test_rlc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0xD8;
    rlc(vm);
    uint8_t expected = 0xB1;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_rlc): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    return 0;
}

int test_rrc(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0x65;
    rrc(vm);
    uint8_t expected = 0xB2;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_rlc): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    return 0;
}

int test_ral(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0xD2;
    ral(vm);
    uint8_t expected = 0xA4;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_ral): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    ral(vm);
    expected = 0x49;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_ral): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    return 0;
}

int test_rar(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0x49;
    rar(vm);
    uint8_t expected = 0x24;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_rar): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    rar(vm);
    expected = 0x92;
    if (st->a != expected) {
        fprintf(stderr, "[ERROR] (test_rar): Expected %02x, got %02x", expected, st->a);
        return 1;
    }
    return 0;
}

int test_cpi(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0x75;
    cpi(vm, 0xDE);
    if (get_flag(st, FLAG_CY) != 1) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_CY = 1");
        return 1;
    }
    if (get_flag(st, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_Z = 0");
        return 1;
    }
    return 0;
}
int test_cmp_r(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0x57;
    st->b = 0x51;
    cmp(vm, REG_B);
    if (get_flag(st, FLAG_CY) != 0) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_CY = 0");
        return 1;
    }
    if (get_flag(st, FLAG_Z) != 0) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_Z = 0");
        return 1;
    }
    return 0;
}
int test_cmp_m(VM *vm) {
    Registers *st = &vm->cpu.regs;
    st->a = 0xE2;
    set_hl(st, 0xA02A);
    vm->mem[0xA02A] = 0xE2;
    cmp(vm, REG_M);
    if (get_flag(st, FLAG_CY) != 0) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_CY = 0");
        return 1;
    }
    if (get_flag(st, FLAG_Z) != 1) {
        fprintf(stderr, "[ERROR] (test_cpi): Expected FLAG_Z = 1");
        return 1;
    }
    return 0;
}

int main() {
    VM *vm = vm_create();
    int (*test_funcs[])(VM *) = {
        test_ori, test_ora_r, test_ora_m, 
        test_ani, test_ana_r, test_ana_m, 
        test_xri, test_xra_r, test_xra_m, 
        test_cma, test_stc, test_cmc, 
        test_cpi, test_cmp_r, test_cmp_m, 
        test_rlc, test_rrc, test_ral, test_rar
    };
    int failures = 0, num_tests = sizeof(test_funcs) / sizeof(test_funcs[0]);
    for (int i = 0; i < num_tests; i++) {
        failures += test_funcs[i](vm);
        vm_reset(vm);
    }
    vm_destroy(vm);
    fprintf(stderr, "[TEST] (logic_ops) %d tests passed out of %d\n", num_tests - failures, num_tests);
    return failures;
}