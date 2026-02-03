//
// Created by Michael on 1/28/2026.
//

#include "../include/cpu.hpp"

#include <bitset>
#include <fstream>
#include <iostream>

cpu::cpu(const std::string& filePath) {
    path = filePath;
    loadProgram();
    loadFont();
}

void cpu::loadProgram() {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        std::cout << "Unable to open file: " << path << std::endl;
        return;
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
    const uint8_t offset = regX * spriteWidth;
    I = spriteStart + offset;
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
    for (int idx = I; idx <= numBytes; idx++) {
        std::bitset<8> byte = ram[idx];
        const int offset = y * 64;
        for (std::size_t i = 0; i < byte.size(); i++) {
            display[x + offset] = static_cast<uint8_t>(byte[i]);
            x++;
        }
        y++;
    }
}

/* Jumps */

// 1NNN, BNNN
void cpu::jump(const uint16_t address, const uint8_t offset = 0) {
    PC = address + offset;
}


/* Arithmetic */

// 7XNN
void cpu::add(uint8_t &reg, const uint8_t byte) {
    reg += byte;
}
