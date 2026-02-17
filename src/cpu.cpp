//
// Created by Michael on 1/28/2026.
//

#include "../include/cpu.hpp"

#include <bitset>
#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>

cpu::cpu(const std::string& filePath) {
    path = filePath;
    loadProgram();
    loadFont();
}

void cpu::instructionCycle() {
    const uint16_t opcode = fetch();
    const std::array<uint8_t, 4> nibbles = decode(opcode);
    execute(nibbles);
    decrementTimers();
    std::this_thread::sleep_for(std::chrono::microseconds(1428));
}

void cpu::loadProgram() {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Unable to open file: " + path);
    }

    uint16_t address = 0x200;
    while (!file.eof()) {
        const uint8_t byte = file.get();
        ram[address] = byte;
        address++;
    }
}

void cpu::loadFont() {
    const uint16_t font[] = {
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
    };

    uint16_t address = 0x050;
    for (const uint16_t sprite : font) {
        ram[address] = sprite;
        address++;
    }
}

uint16_t cpu::fetch() {
    const uint16_t instruction = ram[PC] << 8 | ram[PC + 1];
    PC += 2;
    return instruction;
}

std::array<uint8_t, 4> cpu::decode(const uint16_t opcode) {
    std::array<uint8_t, 4> nibbles = {};
    const uint8_t highByte = (opcode & 0xFF00) >> 8;
    const uint8_t lowByte = (opcode & 0x00FF);

    constexpr uint8_t mask1 = 0xF0;
    constexpr uint8_t mask2 = 0x0F;

    nibbles[0] = (highByte & mask1) >> 4;
    nibbles[1] = highByte & mask2;
    nibbles[2] = (lowByte & mask1) >> 4;
    nibbles[3] = lowByte & mask2;
    return nibbles;
}

void cpu::execute(const std::array<uint8_t, 4> nibbles) {
    switch (nibbles[0]) {
        case 0x0:
            switch (nibbles[3]) {
                case 0x0: clearScreen();
                    break;
                case 0xE: ret();
                    break;
                default: ;
            }
            break;
        case 0x1: jump(assembleNibbles(nibbles[1], nibbles[2], nibbles[3]));
            break;
        case 0x2: call(assembleNibbles(nibbles[1], nibbles[2], nibbles[3]));
            break;
        case 0x3: skipEqImmediate(vRegs[nibbles[1]], assembleNibbles(nibbles[2], nibbles[3]));
            break;
        case 0x4: skipNotEqImmediate(vRegs[nibbles[1]], assembleNibbles(nibbles[2], nibbles[3]));
            break;
        case 0x5: skipEq(vRegs[nibbles[1]], vRegs[nibbles[2]]);
            break;
        case 0x6: loadImmediate(vRegs[nibbles[1]], assembleNibbles(nibbles[2], nibbles[3]));
            break;
        case 0x7: addImmediate(vRegs[nibbles[1]], assembleNibbles(nibbles[2], nibbles[3]));
            break;
        case 0x8:
            switch (nibbles[3]) {
                case 0x0: loadRegister(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x1: bitOr(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x2: bitAnd(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x3: bitXor(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x4: add(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x5: sub(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0x6: shr(vRegs[nibbles[1]], vRegs[nibbles[2]], false);
                    break;
                case 0x7: subn(vRegs[nibbles[1]], vRegs[nibbles[2]]);
                    break;
                case 0xE: shl(vRegs[nibbles[1]], vRegs[nibbles[2]], false);
                    break;
                default: ;
            }
            break;
        case 0x9: skipNotEq(vRegs[nibbles[1]], vRegs[nibbles[2]]);
            break;
        case 0xA: loadImmediate(assembleNibbles(nibbles[1], nibbles[2], nibbles[3]));
            break;
        case 0xB: jump(assembleNibbles(nibbles[1], nibbles[2], nibbles[3]), vRegs[0x0]);
            break;
        case 0xC: rnd(vRegs[nibbles[1]], assembleNibbles(nibbles[2], nibbles[3]));
            break;
        case 0xD: drawScreen(vRegs[nibbles[1]], vRegs[nibbles[2]], nibbles[3]);
            break;
        case 0xE:
            switch (assembleNibbles(nibbles[2], nibbles[3])) {
                case 0x9E: skipPressed(vRegs[nibbles[1]]);
                    break;
                case 0xA1: skipNotPressed(vRegs[nibbles[1]]);
                    break;
                default: ;
            }
            break;
        case 0xF:
            switch (assembleNibbles(nibbles[2], nibbles[3])) {
                case 0x07: loadRegister(vRegs[nibbles[1]], DT);
                    break;
                case 0x0A: loadKey(vRegs[nibbles[1]]);
                    break;
                case 0x15: loadRegister(DT, vRegs[nibbles[1]]);
                    break;
                case 0x18: loadRegister(ST, vRegs[nibbles[1]]);
                    break;
                case 0x1E: add(vRegs[nibbles[1]]);
                    break;
                case 0x29: loadSprite(vRegs[nibbles[1]]);
                    break;
                case 0x33: loadBCD(vRegs[nibbles[1]]);
                    break;
                case 0x55: loadStoreIndex(nibbles[1], true);
                    break;
                case 0x65: loadStoreIndex(nibbles[1], false);
                    break;
                default: ;
            }
            break;
        default: ;
    }
}

uint8_t cpu::assembleNibbles(const uint8_t nibble1, const uint8_t nibble2) {
    return nibble1 << 4 | nibble2;
}

uint16_t cpu::assembleNibbles(const uint8_t nibble1, const uint8_t nibble2, const uint8_t nibble3) {
    return nibble1 << 8 | nibble2 << 4 | nibble3;
}

void cpu::decrementTimers() {
    if (DT > 0) {
        DT--;
    }

    if (ST > 0) {
        ST--;
    }
}

void cpu::setKey(const uint8_t keyValue, const bool isPressed) {
    keyMap[keyValue] = isPressed;
}

/* Subroutines */

// 00EE
void cpu::ret() {
    SP--;
    PC = stack[SP];
}

// 2NNN
void cpu::call(const uint16_t &address) {
    stack[SP] = PC;
    SP++;
    PC = address;
}

/* Loads */

// 6XNN
void cpu::loadImmediate(uint8_t &reg, const uint8_t byte) {
   reg = byte;
}

// ANNN
void cpu::loadImmediate(const uint16_t address) {
    I = address;
}

// 8XY0, FX07, FX15, FX18
void cpu::loadRegister(uint8_t &regX, const uint8_t &regY) {
    regX = regY;
}

// FX29
void cpu::loadSprite(const uint8_t &regX) {
    constexpr uint8_t spriteStart = 0x50;
    constexpr uint8_t spriteWidth = 5;
    const uint8_t offset = (regX & 0x0F) * spriteWidth;
    I = spriteStart + offset;
}

// FX55, FX65
// Store V0 - Vx starting at register I if flag is set
// Otherwise read V0 - Vx from memory starting at I
void cpu::loadStoreIndex(const uint8_t regX, const bool storeFlag) {
    uint8_t reg = 0;
    uint16_t tempIdx = I;
    if (storeFlag) {
        while (reg <= regX) {
            ram[tempIdx] = vRegs[reg];
            tempIdx++;
            reg++;
        }
    }
    else {
        while (reg <= regX) {
            vRegs[reg] = ram[tempIdx];
            tempIdx++;
            reg++;
        }
    }
}

// FX0A
void cpu::loadKey(uint8_t &regX) {
    bool shouldRepeat = true;
    for (const auto& [key, isPressed] : keyMap) {
        if (isPressed) {
            regX = key;
            shouldRepeat = false;
        }
    }

    if (shouldRepeat) {
        PC -= 2;
    }

}

// FX33
void cpu::loadBCD(const uint8_t &regX) {
    const uint8_t ones = regX % 10;
    const uint8_t tens = (regX % 100) / 10;
    const uint8_t hundreds = regX / 100;

    ram[I] = hundreds;
    ram[I + 1] = tens;
    ram[I + 2] = ones;
}

/* Display */

// 00E0
void cpu::clearScreen() {
    for (uint8_t& pixel : display) {
        pixel = 0;
    }
}

// DXYN
void cpu::drawScreen(const uint8_t& regX, const uint8_t& regY, const uint8_t numBytes) {
    int x = regX % 64;
    int y = regY % 32;
    vRegs[0xF] = 0x0;
    for (int idx = I; idx < numBytes + I; idx++) {
        std::bitset<8> byte = ram[idx];
        const int offset = y * 64;
        for (int i = byte.size() - 1; i >= 0; i--) {
            uint8_t *displayPixel = &display[x + offset];
            uint8_t spritePixel = byte[i];
            if (*displayPixel == 0x1 && spritePixel == 0x1) {
                *displayPixel ^= spritePixel;
                vRegs[0xF] = 0x1;
            }
            else {
                *displayPixel |= spritePixel;
            }
            x++;
        }
        x = regX % 64;
        y++;
    }
}

/* Jumps */

// 1NNN, BNNN
void cpu::jump(const uint16_t address, const uint8_t offset) {
    PC = address + offset;
}

/* Skips */

// 3XNN
void cpu::skipEqImmediate(const uint8_t &regX, const uint8_t byte) {
    if (regX == byte) {
        PC += 2;
    }
}

// 5XY0
void cpu::skipEq(const uint8_t &regX, const uint8_t &regY) {
    if (regX == regY) {
        PC += 2;
    }
}

// 4XNN
void cpu::skipNotEqImmediate(const uint8_t &regX, const uint8_t byte) {
    if (regX != byte) {
        PC += 2;
    }
}

// 9XY0
void cpu::skipNotEq(const uint8_t &regX, const uint8_t &regY) {
    if (regX != regY) {
        PC += 2;
    }
}

// EX9E
void cpu::skipPressed(const uint8_t &regX) {
    if (keyMap[regX & 0x0F]) {
        PC += 2;
    }
}

// EXA1
void cpu::skipNotPressed(const uint8_t &regX) {
    if (!keyMap[regX & 0x0F]) {
        PC += 2;
    }
}


/* Arithmetic */

// 7XNN
void cpu::addImmediate(uint8_t &reg, const uint8_t byte) {
    reg += byte;
}

// 8XY4
void cpu::add(uint8_t &regX, const uint8_t &regY) {
    if (const uint16_t temp  = regX + regY; temp > 0xFF) {
        vRegs[0xF] = 0x1;
    }
    regX += regY;
}

// FX1E
void cpu::add(uint8_t &regX) {
    if (const uint16_t temp = I + regX; temp > 0x0FFF) {
        vRegs[0xF] = 0x1;
    }
    I += regX;
}

// 8XY5
void cpu::sub(uint8_t &regX, const uint8_t &regY) {
    if (regX >= regY) {
        vRegs[0xF] = 0x1;
    }
    else {
        vRegs[0xF] = 0x0;
    }
    regX -= regY;
}

// 8XY7
void cpu::subn(uint8_t &regX, const uint8_t &regY) {
    if (regY >= regX) {
        vRegs[0xF] = 0x1;
    }
    else {
        vRegs[0xF] = 0x0;
    }
    regX = regY - regX;
}

void cpu::rnd(uint8_t &regX, const uint8_t byte) {
    const uint8_t randomByte = std::rand() % 0x100;
    regX = randomByte & byte;
}

/* Bitwise Operations */

// 8XY1
void cpu::bitOr(uint8_t &regX, const uint8_t &regY) {
    regX = regX | regY;
}

// 8XY2
void cpu::bitAnd(uint8_t &regX, const uint8_t &regY) {
    regX = regX & regY;
}

// 8XY3
void cpu::bitXor(uint8_t &regX, const uint8_t &regY) {
    regX = regX ^ regY;
}

// 8XY6
void cpu::shr(uint8_t &regX, const uint8_t &regY, bool setXtoY) {
    if (setXtoY) {
        regX = regY;
    }
    const uint8_t lsb = regX & 0x01;
    vRegs[0xF] = lsb;
    regX >>= 1;
}

// 8XYE
void cpu::shl(uint8_t &regX, const uint8_t &regY, bool setXtoY) {
    if (setXtoY) {
        regX = regY;
    }
    const uint8_t msb = (regX & 0x80) >> 7;
    vRegs[0xF] = msb;
    regX <<= 1;
}