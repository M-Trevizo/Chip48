//
// Created by Michael on 1/28/2026.
//

#pragma once

#include <array>
#include <cstdint>
#include <fstream>
#include <string>

class cpu {
private:
    std::array<uint8_t, 4096> ram = {};
    std::array<uint8_t, 16> registers = {};
    uint8_t DT = 0;
    uint8_t ST = 0;
    uint16_t I = 0;
    uint16_t PC = 0x200;
    uint16_t SP = 0;

    int instructionCounter = 0;
    std::string path;
    void loadProgram();
    void loadFont();
    uint16_t fetch();

public:
    explicit cpu(const std::string& filePath);

};
