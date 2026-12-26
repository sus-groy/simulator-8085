#include <stdio.h>
#include "ops/logic.h"
#include "executor/vm.h"
#include "executor/cpu/registers.h"

int main() {
    printf("Welcome to 80085 simulator\n");
    VM *vm = vm_create();
    printf("a = %u\n", vm->cpu.regs.a);
    ori(vm, 0x05);
    printf("a = %u\n", vm->cpu.regs.a);
    vm->cpu.regs.b = 0x3;
    printf("b = %u\n", vm->cpu.regs.b);
    xra(vm, REG_B);
    printf("a = %u\n", vm->cpu.regs.a);
    set_hl(&(vm->cpu.regs), 0xC102);
    vm->mem[0xC102] = 0x23;
    ana(vm, REG_M);
    printf("a = %u\n", vm->cpu.regs.a);
    cma(vm);
    printf("a = %u\n", vm->cpu.regs.a);
    vm_destroy(vm);
    return 0;
}
