#include <iostream>
#include "cartridge.hpp"


int main(int argc, char** argv) {
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <cartridge_file>" << std::endl;
        return 1;
    }
    Cartridge cart(argv[1]);
    std::cout << "Loaded cartridge with size: " << cart.rom_size << " bytes" << std::endl;
    cout << endl;
    return 0;
}
