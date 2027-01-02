#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t a_hi; // Address high high
    // The union exists purely for expressing intent
    union {
        uint8_t ad_lo; // Address low bits
        uint8_t data; // Treating these bits as data
    };
} AddrDataBus;

typedef struct {
    bool ale;
    bool rd_n; // !RD
    bool wr_n; // !WR
    bool io_m; // IO/!M
    bool s0;
    bool s1;
} ControlBus;

typedef struct {
    AddrDataBus chan;
    ControlBus ctrl;

    // The 74LS373 latch for storing the `chan.ad_lo` on `ctrl.ale = true`
    uint8_t latch_a_lo;
} Bus;

// value = IO/!M | S1 | S0
typedef enum {
    // BUS_HALT is also 0b100 (4), since IO/!M is don't care
    // but we'll special case it in code
    BUS_HALT         = 0,  // 0b000
    BUS_MEM_WRITE    = 1,  // 0b001
    BUS_MEM_READ     = 2,  // 0b010
    BUS_OPCODE_FETCH = 3,  // 0b011
    BUS_IO_WRITE     = 5,  // 0b101
    BUS_IO_READ      = 6,  // 0b110
    BUS_INTR_ACK     = 7,  // 0b111
} BusStatus;

// helper APIs

void bus_reset(Bus *);
uint16_t bus_get_addr(const Bus *);
void bus_latch_addr(Bus *);
BusStatus bus_get_status(const Bus *);
void bus_set_status(Bus *, BusStatus);
