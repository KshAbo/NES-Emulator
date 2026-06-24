#include "Bus.h"

Bus::Bus() {
    // Clear RAM contents upon initialization
    for (auto& b : cpuRam) b = 0x00;
}

Bus::~Bus() {
}

void Bus::write(std::uint16_t addr, std::uint8_t data) {
    if (addr >= 0x0000 && addr <= 0xFFFF) {
        // CPU Memory Map
        // $0000 - $07FF : 2KB internal RAM
        // $0800 - $1FFF : Mirrors of internal RAM (x3)
        if (addr >= 0x0000 && addr <= 0x1FFF) {
            cpuRam[addr & 0x07FF] = data;
        }
        // Additional device mappings (PPU, APU, Cartridge) will go here
    }
}

std::uint8_t Bus::read(std::uint16_t addr, bool bReadOnly) {
    std::uint8_t data = 0x00;
    
    if (addr >= 0x0000 && addr <= 0xFFFF) {
        if (addr >= 0x0000 && addr <= 0x1FFF) {
            data = cpuRam[addr & 0x07FF];
        }
        // Additional device mappings will go here
    }
    
    return data;
}
