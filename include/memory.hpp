#pragma once

#include "cartridge.hpp"
#include "cpu.hpp"
#include "common.h"
#include <vector>


class CPU;
class Cartridge;

class Memory{
  public:
    Memory(Cartridge* cart, CPU* cpu);
    ~Memory();
    u8 read(u16 addr);
    void write(u16 addr, u8 val);
  private:
    std::vector<u8> ram;
    std::vector<u8> vram;
    std::vector<u8> oam;
};
