#include "emu.h"
#include "graphics.h"
#include <iostream>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char *argv[])
{
    
    //read in file (first 3584 bytes as that is all that will fit in memory)
    char *filename = argv[1];
    emu Emu;

    std::ifstream input(filename, std::ios::binary); //file input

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

    executeBin(Emu, bytes);

    return 0;
}