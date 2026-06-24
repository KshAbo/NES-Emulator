#ifndef CPU6502_H
#define CPU6502_H

#include <cstdint>

// Forward declaration of Bus
class Bus;

class CPU6502 {
public:
    CPU6502();
    ~CPU6502();

    // Connects the CPU to a memory bus
    void ConnectBus(Bus* n) { bus = n; }

    // --- CPU Core Signals ---
    void clock();   // Performs one clock cycle's worth of execution
    void reset();   // Forces PC to read from $FFFC-$FFFD
    void irq();     // Interrupt Request (Reads from $FFFE-$FFFF)
    void nmi();     // Non-Maskable Interrupt (Reads from $FFFA-$FFFB)

    // --- CPU Registers (State) ---
    std::uint8_t  a      = 0x00;    // Accumulator
    std::uint8_t  x      = 0x00;    // X Register
    std::uint8_t  y      = 0x00;    // Y Register
    std::uint8_t  stp    = 0xFD;    // Stack Pointer (Points to page 1: $0100-$01FF)
    std::uint16_t pc     = 0x0000;  // Program Counter
    std::uint8_t  status = 0x00;    // Processor Status / Flags

    // Status Flags Breakdown Bitmasks
    enum FLAGS6502 {
        C = (1 << 0), // Carry Bit
        Z = (1 << 1), // Zero
        I = (1 << 2), // Disable Interrupts
        D = (1 << 3), // Decimal Mode (Unused on NES, but bit exists)
        B = (1 << 4), // Break
        U = (1 << 5), // Unused (Always 1)
        V = (1 << 6), // Overflow
        N = (1 << 7), // Negative
    };

private:
    Bus* bus = nullptr;

    // --- Internal Bus Access Wrappers ---
    std::uint8_t read(std::uint16_t addr);
    void write(std::uint16_t addr, std::uint8_t data);

    // --- CPU Operation State variables ---
    std::uint8_t  fetched     = 0x00;    // Working input value for ALU
    std::uint16_t addr_abs    = 0x0000;  // Absolute address to fetch from or write to
    std::uint16_t addr_rel    = 0x00;    // Relative branch offset
    std::uint8_t  opcode      = 0x00;    // Instruction currently being executed
    std::uint8_t  cycles      = 0;       // Cycles remaining for the current instruction
    std::uint32_t clock_count = 0;       // Total clock cycles elapsed

    // --- Status Register Helpers ---
    std::uint8_t getFlag(FLAGS6502 f);
    void setFlag(FLAGS6502 f, bool v);

    // --- Addressing Modes ---
    // Returns 1 if an extra cycle is required (e.g. crossing page boundary)
    std::uint8_t IMP(); std::uint8_t IMM();
    std::uint8_t ZP0(); std::uint8_t ZPX();
    std::uint8_t ZPY(); std::uint8_t REL();
    std::uint8_t ABS(); std::uint8_t ABX();
    std::uint8_t ABY(); std::uint8_t IND();
    std::uint8_t IZX(); std::uint8_t IZY();

    // --- Core Instructions ---
    // Placeholder for a few basic ones; returns 1 if an extra cycle is required
    std::uint8_t LDA(); std::uint8_t STA();
    std::uint8_t ADC(); std::uint8_t SBC();
    std::uint8_t JMP();

    // Fetch data via the addressed mode into 'fetched'
    std::uint8_t fetch();

    // --- Instruction Dispatch Table Structure ---
    struct INSTRUCTION {
        const char* name;
        std::uint8_t (CPU6502::*operate)(void);
        std::uint8_t (CPU6502::*addrmode)(void);
        std::uint8_t cycles;
    };
    
    // (Will eventually need an array of 256 of these)
};

#endif // CPU6502_H
