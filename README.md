# Chip-8 Emulator

This is an emulator for the CHIP-8, written in C++.

## Description

This emulator should be able to run any chip8 rom. All opcodes seem to be working correctly, but there are some bugs in other functionalities of the program.

You can run the emulator from the terminal like this:
```console
user@computer:~$ ./chip8emu ROM_NAME.ch8
```

## To Do

1. Refactor messy code.
    1. Remove commented out code
    2. Change class structures
    3. Remove redundant code
    4. Replace debug couts with a better debugging system
2. There seems to be a bug with keyboard input - the keys being used are not in the expected order. Needs more testing. 
3. The program segfaults after exiting the window.
4. Sound implementation.