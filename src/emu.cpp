#include "graphics.h"
#include <SDL.h>
#include <array>
#include <cstdint>
#include <cstdlib> // for rand
#include <ctime>
#include <iostream>
#include <stack>
#include <algorithm>
#include <iterator>
#include <vector>
#include <iomanip> //to print out in 0x format
#include <chrono> //for fps
#include <thread> //for fps


// class emu
// {
    // public:
    //     std::array<uint8_t, 4096> mem{};
    //     uint16_t pc = 0x200; //program counter (ROM data starts at 0x200)
    //     uint16_t I; //index register (points to locations in mem)
    //     uint8_t dt = 0; //delay timer
    //     uint8_t st = 0; //sound timer
    //     std::array<uint8_t, 16> v{}; //variable registers
    //     std::stack<uint16_t> cs; //call stack

    //     std::array<std::array<bool, 64>, 32> display{}; //64x32 pixel display

    // std::size_t font_space = 0x050;
    //set font
emu::emu() 
{
    static constexpr uint8_t fontset[80] = 
        {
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


    std::copy(
        std::begin(fontset),
        std::end(fontset),
        mem.begin() + font_space
    );

//only load program data in from 0x200 onwards (aka 0x0 to 0x1FF only
//contains the font data)  
}
    
// };

uint16_t fetchInst(emu& E)
{
    std::cout << "fetchInst called" << std::endl;
    uint8_t byte1 = E.mem[E.pc]; //first byte of instruction
    uint8_t byte2 = E.mem[E.pc+1]; 
    E.pc = E.pc + 2; //increment the pc for the next instruction
    uint16_t inst = (static_cast<uint16_t>(byte1) << 8) | byte2; //combine the 2 bytes into a 16 bit inst

    std::cout << "inst: " << std::hex << std::uppercase 
    << std::setw(4) << std::setfill('0') << inst << std::endl;
    
    return inst; 
}

void decodeInst(emu& E, uint16_t inst)
{
    uint16_t category = inst & 0xF000; 

    switch(category)
    {
        case 0x0000:
        {
            switch(inst)
            {
                case 0x00E0: //clear screen
                {
                    std::cout << "Clear screen" << std::endl;
                    for (auto& row : E.display) {
                            row.fill(false);
                        }
                    break;
                }
                case 0x00EE: //return from subroutine
                {
                    std::cout << "Return from subroutine" << std::endl;
                    E.pc = E.cs.top(); 
                    std::cout << "PC is now" << E.pc << std::endl;
                    E.cs.pop();
                }
                default:
                    break;
            }
            break;
        }
        case 0x1000: //jump
        {
            std::cout << "Jump" << std::endl;
            E.pc = inst & 0x0FFF;
            std::cout << "Jumped to: " << E.pc << std::endl;
            break;
        }
        case 0x2000: //start subroutine
        {
            std::cout << "Start subroutine" << std::endl;
            E.cs.push(E.pc);
            E.pc = inst & 0x0FFF;
            std::cout << "Starting subroutine at location " << E.pc << std::endl;
            break;
        }
        case 0x3000: //3XNN = skip instruction if VX = NN
        {
            std::cout << "Skip if VX = NN inst" << std::endl;
            uint8_t VX = E.v[(inst & 0x0F00) >> 8];
            uint8_t NN = inst & 0x00FF;
            if(VX == NN)
            {
                std::cout << "VX = NN so skipping";
                E.pc = E.pc + 2; //skip the next instruction
            }
            break;
        }
        case 0x4000: //3XNN = skip instruction if VX != NN
        {
            std::cout << "Skip if VX != NN inst" << std::endl;
            uint8_t VX = E.v[(inst & 0x0F00) >> 8];
            uint8_t NN = inst & 0x00FF;
            if(VX != NN)
            {
                std::cout << "VX != NN so skipping";
                E.pc = E.pc + 2; //skip the next instruction
            }
            break;
            break;
        }
        case 0x5000: //5XY0 skip instruction if VX=VY
        {
            std::cout << "Inst: skip next inst if VX=VY" << std::endl;
            uint8_t VX = E.v[(inst & 0x0F00) >> 8];
            uint8_t VY = E.v[(inst & 0x00F0) >> 4];
            if(VX == VY)
            {
                std::cout << "Skipping inst since VX=VY" << std::endl;
                E.pc = E.pc + 2;
            }
            break;
        }
        case 0x6000: //set register VX to NN (x = 2nd byte, NN = 3rd and 4th)
        {
            std::cout << "Set register " << ((inst & 0x0F00) >> 8) <<  " to " << (inst & 0x00FF) << std::endl;
            E.v[(inst & 0x0F00) >> 8] = inst & 0x00FF; 
            // switch(inst) 
            // {
            //     case 0x6XNN: //set register VX
            //         break;
            //     default:
            //         break;
            // }
            break;
        }
        case 0x7000:
        {
            std::cout << "Add " << (inst & 0x00FF) << " to register " << ((inst & 0x0F00) >> 8) << std::endl;
            E.v[(inst & 0x0F00) >> 8] += inst & 0x00FF; 
            // switch(inst)
            // {
            //     case 0x7XNN: //add value to register VX
            //         break;
            //     default:
            //         break;
            // }
            break;
        }
        case 0x8000:
        {
            std::cout << "Inst is a logic/arithmetic instruction" << std::endl;
            uint8_t last_byte = inst & 0x000F;
            switch(last_byte) {
                case 0x0:  // 8XY0: set VX to VY
                {
                    
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    E.v[X] = VY;
                    std::cout << "Set V" << X << "to " << VY << std::endl;
                    break;
                }
                case 0x1: // 8XY1: Binary OR of VX and VY
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    E.v[X] = E.v[X] | VY;
                    std::cout << "Set V" << X << " to OR of VX and VY" << std::endl;
                    break;
                }
                case 0x2: // 8XY2: Binary AND of VX and VY
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    E.v[X] = E.v[X] & VY;
                    std::cout << "Set V" << X << " to AND of VX and VY" << std::endl;
                    break;
                }
                case 0x3: // 8XY3: Binary XOR of VX and VY
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    E.v[X] = E.v[X] ^ VY;
                    std::cout << "Set V" << X << " to XOR of VX and VY" << std::endl;
                    break;  
                }
                case 0x4: // 8XY3: Add of VX and VY
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    uint16_t result = E.v[X] + VY;
                    if(result > 255)
                    {
                        std::cout << "Overflow: carry flag bit set" << std::endl;
                        E.v[0xF] = 1; //set carry flag
                    }
                    else
                    {
                        E.v[0xF] = 0;
                    }
                    E.v[X] = result & 0xFF;
                    std::cout << "Set V" << X << " to VX + VY" << std::endl;
                    break;
                }
                case 0x5: // VX = VX - VY
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    if(E.v[X] > VY)
                    {
                        std::cout << "Overflow: carry flag bit set" << std::endl;
                        E.v[0xF] = 1;
                    }
                    else
                    {
                        E.v[0xF] = 0;
                    }
                    E.v[X] = E.v[X] - VY;
                    std::cout << "Set V" << X << " to VX - VY" << std::endl;

                    break;
                }
                case 0x6: // shift VX 1 bit to the right    
                {
                    int8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];

                    E.v[X] = VY;
                    if(VY & 0x1 == 0x1)
                    {
                        std::cout << "Rightmost bit was 1 so set flag to 1" << std::endl;
                        E.v[0xF] = 1;
                    }
                    else
                    {
                        E.v[0xF] = 0;
                    }
                    E.v[X] = E.v[X] >> 1;
                    std::cout << "Set V" << X << " to VY shifted right by one bit" << std::endl;
                    break;
                }
                case 0x7: // VX = VY - VX
                {
                    uint8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];
                    if(VY > E.v[X])
                    {
                        std::cout << "Overflow: carry flag bit set" << std::endl;
                        E.v[0xF] = 1;
                    }
                    else
                    {
                        E.v[0xF] = 0;
                    }
                    E.v[X] = VY - E.v[X];
                    std::cout << "Set V" << X << " to VX - VY" << std::endl;
                    break;
                }
                case 0xE: //shift one bit to the left
                {
                    int8_t X = (inst & 0x0F00) >> 8;
                    uint8_t VY = E.v[(inst & 0x00F0) >> 4];

                    E.v[X] = VY;
                    if(VY & 0x8 == 0x8)
                    {
                        std::cout << "Leftmost bit was 1 so set flag to 1" << std::endl;
                        E.v[0xF] = 1;
                    }
                    else
                    {
                        E.v[0xF] = 0;
                    }
                    E.v[X] = E.v[X] << 1;
                    std::cout << "Set V" << X << " to VY shifted left by one bit" << std::endl;
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        case 0x9000: // 9XY0: skip if VX and VY are not equal
        {
            std::cout << "Inst: skip next inst if VX!=VY" << std::endl;
            uint8_t VX = E.v[(inst & 0x0F00) >> 8];
            uint8_t VY = E.v[(inst & 0x00F0) >> 4];
            if(VX != VY)
            {
                std::cout << "Skipping inst since VX!=VY" << std::endl;
                E.pc = E.pc + 2;
            }
            break;
        }
        case 0xA000:
        {
            std::cout << "Set register index I to " << (inst & 0x0FFF) << std::endl;
            E.I = inst & 0x0FFF;
            // switch(inst)
            // {
            //     case 0xANNN: //set register index I
            //         break;
            //     default;
            //         break;
            // }
            break;
        }
        case 0xB000: //jump with offset
        {
            std::cout << "Jump to: " << (inst & 0x0FFFF) << " with offset: " << E.v[0x0] << std::endl;
            E.pc = (inst & 0x0FFFF) + E.v[0x0];
            break;
        }
        case 0xC000: // CXNN = generate rand number, AND with NN, put in VX
        {
            std::srand(std::time({})); //set random seed using computer time
            uint8_t rand_num = std::rand() % 256;
            uint8_t X = (inst & 0x0F00) >> 8;
            uint8_t NN = (inst & 0x00FF);
            E.v[X] = rand_num & NN;
            std::cout << "Placed random number " << E.v[X] << "into V" << X << std::endl;
            break;
        }
        case 0xD000: //DXYN: draw
        {
            std::cout << "Draw" << std::endl;
            //for display array it goes [Y][X] not [X][Y]
            //X = horizontal coord in V[x]
            //Y = vertical coord in V[y]
            //N = N pixels tall
            uint8_t X0 = E.v[(inst & 0x0F00) >> 8] % 64;
            uint8_t Y0 = E.v[(inst & 0x00F0) >> 4] % 32;
            uint8_t N = inst & 0x000F;
            uint8_t current_byte;
            E.v[0xF] = 0;

            for(int i = 0; i < N; i++)
            {
                // if(Y > 31)
                // {
                //     break;
                // }
                current_byte = E.mem[E.I + i];
                for(int j = 0; j < 8; j++)
                {
                    // if(X > 63)
                    // {
                    //     break;
                    // }
                    bool current_pixel = (current_byte >> (7-j)) & 0x1;
                    if(!current_pixel)
                    {
                        continue;
                    }

                    uint8_t X = (X0 + j) % 64;
                    uint8_t Y = (Y0 + i) % 32;
                    if(E.display[Y][X])
                    {
                        //E.display[Y][X] = false;
                        E.v[0xF] = 1;
                    }
                    E.display[Y][X] ^= true;
                    // X = X + 1;

                }
                // X = X - 8;
                // Y = Y + 1;
            }
            // switch(inst)
            // {
            //     case 0xDXYN: //display/draw
            //         break;
            //     default:
            //         break;
            // }
            break;
        }
        case 0xE000: //skip instructions
        {
            uint8_t last_digit = inst & 0x000F;
            switch(last_digit)
            {
                case 0x1: // EXA1: skip if key in VX is not pressed
                {
                    uint8_t VX = E.v[(inst & 0x0F00) >> 8];
                    if(!E.keys[VX])
                    {
                        std::cout << VX << " was not pressed, so skipping inst" << std::endl;
                        E.pc = E.pc + 2;
                    }
                    break;
                }
                case 0xE: //skip if key is pressed
                {
                    uint8_t VX = E.v[(inst & 0x0F00) >> 8];
                    if(E.keys[VX])
                    {
                        std::cout << VX << " was pressed, so skipping inst" << std::endl;
                        E.pc = E.pc + 2;
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
            break;
        }
        case 0xF000:
        {
            uint8_t last_digits = inst & 0x00FF;
            uint8_t X = (inst & 0x0F00) >> 8;
            uint8_t VX = E.v[X];
            switch(last_digits)
            {
                case 0x07: //set VX to current value of the delay timer
                {
                    E.v[X] = E.dt;
                    std::cout << "Set V" << X << " to delay timer value" << E.dt << std::endl;
                    break;
                }
                case 0x15: //set the delay timer to the value in VX
                {
                    E.dt = E.v[X];
                    std::cout << "Set delay timer value to VX value" << E.v[X] << std::endl;
                    break;
                }
                case 0x18: //set the sound timer to the value in VX
                {
                    E.st = E.v[X];
                    std::cout << "Set sound timer value to VX value" << E.v[X] << std::endl;
                    break;
                }
                case 0x1E: //add VX to index register I (no overflow)
                {
                    E.I = E.I + VX;
                    std::cout << "Added " << VX << " to index register" << std::endl;
                    break;
                }
                case 0x0A: //wait for key input (valid keys are 0 - F)
                {
                    // if(!E.keys[VX])
                    // {
                    //     E.pc = E.pc - 2; //if key is not pressed, decrement PC by 2 so instruction repeats
                    // }
                    bool keyPressed = false;

                    for (int k = 0; k < 16; k++) {
                        if (E.keys[k]) {
                            E.v[X] = k;   // store key index
                            keyPressed = true;
                            break;
                        }
                    }

                    if (!keyPressed) {
                        E.pc = E.pc - 2;
                    }
                    break;
                }
                case 0x29: //index register I set to address of hex character in VX
                {
                    E.I = 0x050 + 5*VX;
                    //point I to the correct char in memory
                    break;
                }
                case 0x33: //binary-coded decimal conversion of VX
                {
                    E.mem[E.I] = VX / 100;
                    E.mem[E.I+1] = (VX / 10) % 10;
                    E.mem[E.I+2] = VX % 10;
                    //eg. 0x9C in VX = 156, so E.mem[I] = 1, E.mem[I+1] = 5, E.mem[I+2] = 6

                    break;
                }
                case 0x55: //store registers to memory
                {
                    for (int i = 0; i <= X; i++)
                    {
                        E.mem[E.I+i] = E.v[i];
                    }
                    std::cout << "Stored registers V0 to V" << X << " into memory" << std::endl;
                    //E.mem[I] = V0, E.mem[I+1] = V1, ... E.mem[I+X] = VX.
                    break;
                }
                case 0x65: // load registers from memory
                {
                    // V0 = E.mem[I], ... VX = E.mem[I + X].
                    for (int i = 0; i <= X; i++)
                    {
                        E.v[i] = E.mem[E.I+i];
                    }
                    std::cout << "Loaded data into registers V0 to V" << X << std::endl;
                    break;
                }
                default:
                {
                    break;
                }

            }
            break;
        }
    }


}

void executeBin(emu& E, std::vector<uint8_t> bytes) 
{
    std::cout << "executeBin called" << std::endl;
    for (int i = 0; i < bytes.size(); i++) {
            E.mem[0x200+i] = bytes[i];
            //std::cout << "mem looks like" << E.mem[0x200+i] << std::endl;
        }

    //create renderer
    Graphics gfx;
    SDL_Renderer* renderer = initRenderer(gfx);

    //tickrate system
    double fps = 60.0;
    auto frameDuration = std::chrono::seconds(1) / fps;

    auto prevTime = std::chrono::steady_clock::now();

    E.pc = 0x200;
    int i = 0;
    while(E.running) {
        auto currentTime = std::chrono::steady_clock::now();

        std::chrono::milliseconds deltaTime = 
            std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - prevTime);

        prevTime = currentTime;

        uint16_t inst = fetchInst(E);
        decodeInst(E, inst);
        renderDisplay(renderer, E.display);
        handleInput(E);
        i++;

        if((unsigned int)E.dt > 0)
        {
            E.dt = E.dt - 1;
            std::cout << "Delay timer is now: " << (unsigned int)E.dt << std::endl;
        }
        if((unsigned int)E.st > 0)
        {
            E.st = E.st - 1;
            std::cout << "Sound timer is now: " << (unsigned int)E.st << std::endl;
        }
        if(deltaTime < frameDuration)
        {
            std::this_thread::sleep_for(frameDuration - deltaTime);
        }
    }

    // SDL_DestroyWindow(window);
    // SDL_Quit();
    close(gfx);
}


