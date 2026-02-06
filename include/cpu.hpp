//
// Created by Michael on 1/28/2026.
//

#pragma once

#include <array>
#include <cstdint>
#include <string>

using DisplayArray = std::array<uint8_t, 64 * 32>;

class cpu {
private:
    uint8_t vRegs[16] = {};
    uint8_t DT = 0;
    uint8_t ST = 0;
    uint16_t I = 0;

    std::array<uint8_t, 4096> ram = {};
    std::array<uint16_t, 16> stack = {};
    uint16_t PC = 0x200;
    uint16_t SP = 0;
    std::array<uint8_t, 64 * 32> display = {};

    int instructionCounter = 0;
    std::string path;
    void loadProgram();
    void loadFont();
    uint16_t fetch();
    std::array<uint8_t, 4> decode(uint16_t opcode);
    void execute(std::array<uint8_t, 4> nibbles);

public:
    explicit cpu(const std::string& filePath);

    void instructionCycle();
    DisplayArray getDisplay() const { return display; }

    // Loads
    static void loadImmediate(uint8_t &reg, uint8_t byte);
    void loadImmediate(uint16_t address);
    static void loadRegister(uint8_t &regX, const uint8_t &regY);
    void loadSprite(const uint8_t &regX);

    // Display
    void clearScreen();
    void drawScreen(const uint8_t& regX, const uint8_t& regY, uint8_t numBytes);

    // Jumps
    void jump(uint16_t address, uint8_t offset = 0);

    // arithmetic
    static void add(uint8_t& reg, uint8_t byte);
};
