#include <iostream>
#include "cartridge.hpp"


int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <cartridge_file>" << std::endl;
        return 1;
    }
    Cartridge cart(argv[1]);
    std::cout << "Loaded cartridge with size: " << cart.rom_size << " bytes" << std::endl;
    std::cout << cart.rom_data << std::endl;
    // rom data start at 0x150
    for (int i = 0x150; i << cart.rom_size; i++) {
      cout << std::hex << (int)cart.rom_data[i];
    }
    cout << endl;
    return 0;
}
