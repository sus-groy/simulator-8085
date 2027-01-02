#include <string.h>
#include <stdbool.h>
#include "executor/bus.h"

void bus_reset(Bus *bus) {
    memset(bus, 0x00, sizeof(*bus)); // default to zero
    // the high ones in ctrl pins
    bus->ctrl.rd_n = true;
    bus->ctrl.wr_n = true;
    bus->ctrl.s0 = true;
    bus->ctrl.s1 = true;
}

uint16_t bus_get_addr(const Bus *bus) {
    return ((uint16_t) bus->chan.a_hi << 8) | bus->latch_a_lo;
}

void bus_latch_addr(Bus *bus) {
    if (bus->ctrl.ale)
        bus->latch_a_lo = bus->chan.ad_lo;
}

BusStatus bus_get_status(const Bus *bus) {
    // packed as IO/!M | S1 | S0
    uint8_t status = ((uint8_t) bus->ctrl.io_m  << 2) |
                     ((uint8_t) bus->ctrl.s1    << 1) |
                     ((uint8_t) bus->ctrl.s0    << 0);

    return status == 4 ? BUS_HALT : (BusStatus) status; 
}

void bus_set_status(Bus *bus, BusStatus status) {
    bus->ctrl.io_m = status & 4;
    bus->ctrl.s1 = status & 2;
    bus->ctrl.s0 = status & 1;
}
