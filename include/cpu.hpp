//
// Created by Michael on 1/28/2026.
//

#pragma once

#include <array>
#include <cstdint>
#include <map>
#include <string>
#include <bits/chrono.h>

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
    std::map<uint8_t, bool> keyMap = {
        { 0x01, false },
        { 0x02, false },
        { 0x03, false },
        { 0x0C, false },
        { 0x04, false },
        { 0x05, false },
        { 0x06, false },
        { 0x0D, false },
        { 0x07, false },
        { 0x08, false },
        { 0x09, false },
        { 0x0E, false },
        { 0x0A, false },
        { 0x00, false },
        { 0x0B, false },
        { 0x0F, false },
    };

    std::string path;
    void loadProgram();
    void loadFont();
    uint16_t fetch();
    std::array<uint8_t, 4> decode(uint16_t opcode);
    void execute(std::array<uint8_t, 4> nibbles);
    static uint8_t assembleNibbles(uint8_t nibble1, uint8_t nibble2);
    static uint16_t assembleNibbles(uint8_t nibble1, uint8_t nibble2, uint8_t nibble3);
    void decrementTimers();

    // Subroutines
    void ret();
    void call(const uint16_t &address);

    // Loads
    static void loadImmediate(uint8_t &reg, uint8_t byte);
    void loadImmediate(uint16_t address);
    static void loadRegister(uint8_t &regX, const uint8_t &regY);
    void loadSprite(const uint8_t &regX);
    void loadStoreIndex(uint8_t regX, bool storeFlag);
    void loadKey(uint8_t &regX);
    void loadBCD(const uint8_t &regX);

    // Display
    void clearScreen();
    void drawScreen(const uint8_t &regX, const uint8_t &regY, uint8_t numBytes);

    // Jumps
    void jump(uint16_t address, uint8_t offset = 0);

    // Skips
    void skipEqImmediate(const uint8_t &regX, uint8_t byte);
    void skipEq(const uint8_t &regX, const uint8_t &regY);
    void skipNotEqImmediate(const uint8_t &regX, uint8_t byte);
    void skipNotEq(const uint8_t &regX, const uint8_t &regY);
    void skipPressed(const uint8_t &regX);
    void skipNotPressed(const uint8_t &regX);

    // Arithmetic
    static void addImmediate(uint8_t &reg, uint8_t byte);
    void add(uint8_t &regX, const uint8_t &regY);
    void add(uint8_t &regX);
    void sub(uint8_t &regX, const uint8_t &regY);
    void subn(uint8_t &regX, const uint8_t &regY);
    void rnd(uint8_t &regX, uint8_t byte);

    // Bitwise Operations
    void bitOr(uint8_t &regX, const uint8_t &regY);
    void bitAnd(uint8_t &regX, const uint8_t &regY);
    void bitXor(uint8_t &regX, const uint8_t &regY);
    void shr(uint8_t &regX, const uint8_t &regY, bool setXtoY);
    void shl(uint8_t &regX, const uint8_t &regY, bool setXtoY);

public:
    explicit cpu(const std::string& filePath);

    void instructionCycle();
    DisplayArray getDisplay() const { return display; }
    uint8_t getSoundTimer() const { return DT; }
    void setKey(uint8_t keyValue, bool isPressed);
};
