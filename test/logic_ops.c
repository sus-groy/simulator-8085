#include "testframe.h"
#include "ops/logic.h"
#include "executor/vm.h"
#include "executor/cpu/registers.h"

static VM *vm;
static void reset(void) { vm_reset(vm); }

#define CHECK_A(expected) \
    ASSERT(vm->cpu.regs.a == (expected), "expected %02x, got %02x", (expected), vm->cpu.regs.a)

#define CHECK_FLAG(flag, expected) \
    ASSERT(get_flag(&vm->cpu.regs, flag) == (expected))

#define CHECK_PSZ(p, s, z)     \
    do                         \
    {                          \
        CHECK_FLAG(FLAG_P, p); \
        CHECK_FLAG(FLAG_S, s); \
        CHECK_FLAG(FLAG_Z, z); \
    } while (0)

static void test_ori(void) {
    vm->cpu.regs.a = 0x40;
    ori(vm, 0x04);
    CHECK_A(0x44);
    CHECK_PSZ(1, 0, 0);

    vm->cpu.regs.a = 0x00;
    ori(vm, 0x00);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_ora_r(void) {
    vm->cpu.regs.a = 0x23;
    vm->cpu.regs.b = 0x34;
    ora(vm, REG_B);
    CHECK_A(0x37);
    CHECK_PSZ(0, 0, 0);

    vm->cpu.regs.a = 0x00;
    vm->cpu.regs.c = 0x00;
    ora(vm, REG_C);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_ora_m(void) {
    vm->cpu.regs.a = 0x12;
    set_hl(&vm->cpu.regs, 0xC102);
    vm->mem[0xC102] = 0x43;
    ora(vm, REG_M);
    CHECK_A(0x53);
    CHECK_PSZ(1, 0, 0);

    vm->cpu.regs.a = 0x00;
    set_hl(&vm->cpu.regs, 0xC152);
    vm->mem[0xC152] = 0x00;
    ora(vm, REG_M);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_ani(void) {
    vm->cpu.regs.a = 0xDA;
    ani(vm, 0xA4);
    CHECK_A(0x80);
    CHECK_PSZ(0, 1, 0);

    vm->cpu.regs.a = 0x97;
    ani(vm, 0x68);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_ana_r(void) {
    vm->cpu.regs.a = 0x1B;
    vm->cpu.regs.b = 0xAD;
    ana(vm, REG_B);
    CHECK_A(0x09);
    CHECK_PSZ(1, 0, 0);

    vm->cpu.regs.a = 0x97;
    vm->cpu.regs.c = 0x68;
    ana(vm, REG_C);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_ana_m(void) {
    vm->cpu.regs.a = 0xD6;
    set_hl(&vm->cpu.regs, 0xC003);
    vm->mem[0xC003] = 0x9D;
    ana(vm, REG_M);
    CHECK_A(0x94);
    CHECK_PSZ(0, 1, 0);

    vm->cpu.regs.a = 0x5B;
    set_hl(&vm->cpu.regs, 0xC053);
    vm->mem[0xC053] = 0xA4;
    ana(vm, REG_M);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_xri(void) {
    vm->cpu.regs.a = 0x24;
    xri(vm, 0x91);
    CHECK_A(0xB5);
    CHECK_PSZ(0, 1, 0);

    vm->cpu.regs.a = 0x8D;
    xri(vm, 0x8D);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_xra_r(void) {
    vm->cpu.regs.a = 0x89;
    vm->cpu.regs.b = 0x09;
    xra(vm, REG_B);
    CHECK_A(0x80);
    CHECK_PSZ(0, 1, 0);

    vm->cpu.regs.a = 0x8D;
    vm->cpu.regs.c = 0x8D;
    xra(vm, REG_C);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_xra_m(void) {
    vm->cpu.regs.a = 0x44;
    set_hl(&vm->cpu.regs, 0xC200);
    vm->mem[0xC200] = 0xF9;
    xra(vm, REG_M);
    CHECK_A(0xBD);
    CHECK_PSZ(1, 1, 0);

    vm->cpu.regs.a = 0x62;
    set_hl(&vm->cpu.regs, 0xC250);
    vm->mem[0xC250] = 0x62;
    xra(vm, REG_M);
    CHECK_A(0x00);
    CHECK_PSZ(1, 0, 1);
}

static void test_cma(void) {
    vm->cpu.regs.a = 0x7A;
    cma(vm);
    CHECK_A(0x85);
}

static void test_stc(void) {
    stc(vm);
    CHECK_FLAG(FLAG_CY, 1);
}

static void test_cmc(void) {
    cmc(vm);
    CHECK_FLAG(FLAG_CY, 1);
    cmc(vm);
    CHECK_FLAG(FLAG_CY, 0);
}

static void test_rlc(void) {
    vm->cpu.regs.a = 0xD8;
    rlc(vm);
    CHECK_A(0xB1);
    CHECK_FLAG(FLAG_CY, 1);
}

static void test_rrc(void) {
    vm->cpu.regs.a = 0x65;
    rrc(vm);
    CHECK_A(0xB2);
    CHECK_FLAG(FLAG_CY, 1);
}

static void test_ral(void) {
    vm->cpu.regs.a = 0xD2;
    ral(vm);
    CHECK_A(0xA4);
    CHECK_FLAG(FLAG_CY, 1);
    ral(vm);
    CHECK_A(0x49);
    CHECK_FLAG(FLAG_CY, 1);
}

static void test_rar(void) {
    vm->cpu.regs.a = 0x49;
    rar(vm);
    CHECK_A(0x24);
    CHECK_FLAG(FLAG_CY, 1);
    rar(vm);
    CHECK_A(0x92);
    CHECK_FLAG(FLAG_CY, 0);
}

static void test_cpi(void) {
    vm->cpu.regs.a = 0x75;
    cpi(vm, 0xDE);
    CHECK_PSZ(0, 1, 0);
    CHECK_FLAG(FLAG_CY, 1);
    CHECK_FLAG(FLAG_AC, 1);
}

static void test_cmp_r(void) {
    vm->cpu.regs.a = 0x57;
    vm->cpu.regs.b = 0x51;
    cmp(vm, REG_B);
    CHECK_PSZ(1, 0, 0);
    CHECK_FLAG(FLAG_CY, 0);
    CHECK_FLAG(FLAG_AC, 0);
}

static void test_cmp_m(void) {
    vm->cpu.regs.a = 0xE2;
    set_hl(&vm->cpu.regs, 0xA02A);
    vm->mem[0xA02A] = 0xE2;
    cmp(vm, REG_M);
    CHECK_PSZ(1, 0, 1);
    CHECK_FLAG(FLAG_CY, 0);
    CHECK_FLAG(FLAG_AC, 0);
}

int main(void) {
    vm = vm_create();
    test_setup = reset;

    int failures = RUN(
        test_ori, test_ora_r, test_ora_m,
        test_ani, test_ana_r, test_ana_m,
        test_xri, test_xra_r, test_xra_m,
        test_cma, test_stc, test_cmc,
        test_cpi, test_cmp_r, test_cmp_m,
        test_rlc, test_rrc, test_ral, test_rar
    );

    vm_destroy(vm);
    return failures;
}
