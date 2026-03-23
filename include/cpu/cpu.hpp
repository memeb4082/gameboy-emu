#pragma once

#include "common.h"
#include "memory.hpp"

class CPU { 
  private:
    /* registers */
    u8 a, b, c, d, e, h, l;
    u16 sp, pc;
    u8 f; // flags
    /* timing */
    uint32_t cycles;
    uint32_t t_cycles;
    /* execution */
    void execute();
    void fetch_decode();
  public:
    CPU();
    ~CPU();

    void reset();
    void step();
    void interupt();

    /* registers */
    u8 get_a() const { return a; }
    u16 get_pc() const { return pc; }
    void set_pc(u16 val) { pc = val; } 
    /* flags */
    bool get_zero() const { return (f & 0x80) != 0; }
    bool get_subtract() const { return (f & 0x40) != 0; }
    bool get_half_carry() const { return (f & 0x20) != 0; }
    bool get_carry() const { return (f & 0x10) != 0; }
    void set_zero(bool val) { f = (f & 0x7F) | (val ? 0x80 : 0); }
    void set_subtract(bool val) { f = (f & 0xBF) | (val ? 0x40 : 0); }
    void set_half_carry(bool val) { f = (f & 0xDF) | (val ? 0x20 : 0); }
    void set_carry(bool val) { f = (f & 0xEF) | (val ? 0x10 : 0); }
};
