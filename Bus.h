#ifndef BUS_H
#define BUS_H

#include <cstdint>
#include <array>

class CPU6502; // Forward declaration

class Bus {
public:
    Bus();
    ~Bus();

    // Devices connected to the bus
    CPU6502* cpu = nullptr;
    
    // The NES has 2KB of internal RAM
    std::array<std::uint8_t, 2048> cpuRam;

    // Bus read/write interface
    void write(std::uint16_t addr, std::uint8_t data);
    std::uint8_t read(std::uint16_t addr, bool bReadOnly = false);
};

#endif // BUS_H
