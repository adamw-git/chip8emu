#ifndef __GRAPHICS_H__
#define __GRAPHICS_H__

#include <SDL.h>
#include <iostream>
#include <array>
#include "emu.h"
//void testGraphics();

struct Graphics {
    SDL_Window* window;
    SDL_Renderer* renderer;
};


SDL_Renderer* initRenderer(Graphics&);

void close(Graphics&);

void renderDisplay(SDL_Renderer* renderer,
                   const std::array<std::array<bool, 64>, 32>& display);

void handleInput(emu& E);

#endif