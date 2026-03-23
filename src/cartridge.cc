#include "cartridge.hpp"
#include <fstream>
#include "stdio.h"

Cartridge::Cartridge(string file_name) {
  std::ifstream t;
  t.open(file_name, std::ios::binary);
  t.seekg(0, std::ios::end);
  rom_size = t.tellg();
  t.seekg(0, std::ios::beg);
  rom_data = new uint8_t[rom_size];
  t.read((char*)rom_data, rom_size);
  t.close();
  cout << "Loaded ROM: " << file_name << " (" << rom_size << " bytes)"
       << endl;
  title = string((char*)&rom_data[0x0134], 16);
  manufacturer = string((char*)&rom_data[0x013F], 4);
  cout << "Title: " << title << endl;
  cout << "Manufacturer: " << manufacturer << endl;
  cout << "Rom data: " << endl;
};
Cartridge::~Cartridge() { delete[] rom_data; };
