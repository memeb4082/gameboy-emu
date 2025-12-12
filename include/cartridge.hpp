#pragma once
#include <common.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>


class Cartridge {
  public:
    Cartridge(const char* filename);
    std::string get_title() const;
    std::string get_manufacturer_code() const;
    std::string get_cgb_flag() const;
    std::string get_sgb_flag() const;
  private:
    std::vector<unsigned char> data;
    bool get_checksum_valid() const;
};
