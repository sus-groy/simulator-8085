#include <stdlib.h>
#include <string.h>
#include "executor/vm.h"
#include "executor/bus.h"

void vm_reset(VM *vm) {
    // zero out the CPU state
    // the timing being zero too means its at M1 T1, ready
    // also the address source is A_PC
    memset(&vm->cpu, 0x00, sizeof(vm->cpu));
    bus_reset(&vm->bus); // idle state the BUS
}

void vm_clear(VM *vm) {
    vm_reset(vm);
    memset(vm->mem, 0x00, VM_MEM_SIZE); // plus zero out the memory
    memset(vm->io, 0x00, VM_IO_SIZE); // also the IO ports
}

VM *vm_create(void) {
    VM *vm = malloc(sizeof(*vm));
    if (vm != NULL) // got back a real allocation
        vm_clear(vm);
    return vm;
}

void vm_destroy(VM *vm) {
    if (vm != NULL)
        free(vm);
}

void board_tick(VM *vm) {
    Bus *bus = &vm->bus;
    if (bus->ctrl.ale)
        bus->latch_a_lo = bus->chan.ad_lo;

    // prolly handle !INTA later

    // none of these are active
    if (bus->ctrl.rd_n && bus->ctrl.wr_n)
        return;

    uint16_t addr = bus->latch_a_lo;
    // if IO/!M is low, its a memory read
    if (!bus->ctrl.io_m) addr |= bus->chan.a_hi << 8;
    uint8_t *loc = (bus->ctrl.io_m ? vm->io : vm->mem) + addr;
    
    if (!bus->ctrl.rd_n) bus->chan.data = *loc;
    if (!bus->ctrl.wr_n) *loc = bus->chan.data;
}
