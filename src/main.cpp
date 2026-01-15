#include "emu.h"
#include "graphics.h"
#include <iostream>
#include <fstream>
#include <iterator>
#include <vector>
#include <SDL.h>

int main(int argc, char *argv[])
{
    
    //test graphics
    //testGraphics();
    
    //read in file (first 3584 bytes as that is all that will fit in memory)
    char *filename = argv[1];
    emu Emu;

    std::ifstream input(filename, std::ios::binary);

    if(!input)
    {
        std::cerr << "Could not open file." << std::endl;
        return 1;
    }

    std::vector<uint8_t> bytes(
        (std::istreambuf_iterator<char>(input)),
        (std::istreambuf_iterator<char>())
    );

    input.close();

    // std::cout << "Read " << bytes.size() << " bytes using iterators." << std::endl;
    // for (int i = 0; i < bytes.size(); i++) {
    //         std::cout << bytes[i] << " ";
    //     }

    executeBin(Emu, bytes);

    return 0;
}