#pragma once

#include "common.h"
#include "string.h"
#include "memory.hpp"
class Cartridge {

  public:
    Cartridge(string file_name);
    ~Cartridge();
    u8* rom_data;
    u8* ram_data;
    u32 rom_size;
    string title;
    string manufacturer;
    u8 get_reg8(char reg);
    u16 get_reg16(string reg);
  private:
    u8 flags;
};
