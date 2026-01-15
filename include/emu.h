#ifndef __EMU_H__
#define __EMU_H__

#include <array>
#include <cstdint>
// #include <iostream>
#include <stack>
// #include <algorithm>
// #include <iterator>
#include <vector>


class emu
{
    public:
        emu();
        std::array<uint8_t, 4096> mem{};
        uint16_t pc = 0x200; //program counter (ROM data starts at 0x200)
        uint16_t I; //index register (points to locations in mem)
        uint8_t dt = 0; //delay timer
        uint8_t st = 0; //sound timer
        std::array<uint8_t, 16> v{}; //variable registers
        std::stack<uint16_t> cs; //call stack

        std::array<std::array<bool, 64>, 32> display{}; //64x32 pixel display
        std::size_t font_space = 0x050;

        std::array<bool, 16> keys; //keyboard input
        bool running = true;
};

uint16_t fetchInst(emu& E);

void decodeInst(emu& E, uint16_t inst);

void executeBin(emu& E, std::vector<uint8_t> bytes);

#endif