#include <SDL.h>
#include <iostream>
#include <array>
#include "emu.h"
#include "graphics.h"

SDL_Renderer* initRenderer(Graphics&)
{
    if(SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return NULL;
    }

    SDL_Window* window = SDL_CreateWindow(
        "chip8emu",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640, 320,
        SDL_WINDOW_SHOWN
    );

    if(!window)
    {
        std::cerr << "Window failed: " << SDL_GetError() << std::endl;
        return NULL;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    return renderer;
}

void close(Graphics& gfx)
{
    SDL_DestroyRenderer(gfx.renderer);
    SDL_DestroyWindow(gfx.window);
    SDL_Quit();
}

// void testGraphics()
// {

//     if(SDL_Init(SDL_INIT_VIDEO) != 0)
//     {
//         std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
//         return;
//     }

//     SDL_Window* window = SDL_CreateWindow(
//         "chip8emu",
//         SDL_WINDOWPOS_CENTERED,
//         SDL_WINDOWPOS_CENTERED,
//         640, 320,
//         SDL_WINDOW_SHOWN
//     );

//     if(!window)
//     {
//         std::cerr << "Window failed: " << SDL_GetError() << std::endl;
//         return;
//     }

//     SDL_Renderer* renderer = SDL_CreateRenderer(
//         window, -1, SDL_RENDERER_ACCELERATED
//     );

//     //clear screen
//     SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
//     SDL_RenderClear(renderer);

//     //draw a white pixel (scaled)
//     SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
//     SDL_Rect pixel = {10 * 10, 5 * 10, 10, 10};
//     SDL_RenderFillRect(renderer, &pixel);

//     //show pixel
//     SDL_RenderPresent(renderer);

//     //keep window open for 2 seconds
//     SDL_Delay(2000);

//     SDL_DestroyRenderer(renderer);
//     SDL_DestroyWindow(window);
//     SDL_Quit();
// }

void renderDisplay(SDL_Renderer* renderer,
                   const std::array<std::array<bool, 64>, 32>& display)
{
    const int SCALE = 10;
    //reset screen to black
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    //draw white pixels
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

    for(int y = 0; y < 32; y++)
    {
        for(int x = 0; x < 64; x++)
        {
            if(display[y][x])
            {
                SDL_Rect pixel = {
                    x * SCALE,
                    y * SCALE,
                    SCALE,
                    SCALE
                };
                SDL_RenderFillRect(renderer, &pixel);
            }
        }
    }

    SDL_RenderPresent(renderer);
}


void handleInput(emu& E)
{
    SDL_Event event;
    while(SDL_PollEvent(&event))
    {
        switch(event.type)
        {
            case SDL_QUIT:
            {
                E.running = false;
                break;
            }
            case SDL_KEYDOWN:
            {
                switch(event.key.keysym.sym)
                {
                    case SDLK_1:
                    {
                        E.keys[0] = true;
                        break;
                    }
                    case SDLK_2:
                    {
                        E.keys[1] = true;
                        break;
                    }
                    case SDLK_3:
                    {
                        E.keys[2] = true;
                        break;
                    }
                    case SDLK_4:
                    {
                        E.keys[3] = true;
                        break;
                    }
                    case SDLK_q:
                    {
                        E.keys[4] = true;
                        break;
                    }
                    case SDLK_w:
                    {
                        E.keys[5] = true;
                        break;
                    }
                    case SDLK_e:
                    {
                        E.keys[6] = true;
                        break;
                    }
                    case SDLK_r:
                    {
                        E.keys[7] = true;
                        break;
                    }
                    case SDLK_a:
                    {
                        E.keys[8] = true;
                        break;
                    }
                    case SDLK_s:
                    {
                        E.keys[9] = true;
                        break;
                    }
                    case SDLK_d:
                    {
                        E.keys[10] = true;
                        break;
                    }
                    case SDLK_f:
                    {
                        E.keys[11] = true;
                        break;
                    }
                    case SDLK_z:
                    {
                        E.keys[12] = true;
                        break;
                    }
                    case SDLK_x:
                    {
                        E.keys[13] = true;
                        break;
                    }
                    case SDLK_c:
                    {
                        E.keys[14] = true;
                        break;
                    }
                    case SDLK_v:
                    {
                        E.keys[15] = true;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            case SDL_KEYUP:
            {
                switch(event.key.keysym.sym)
                {
                    case SDLK_1:
                    {
                        E.keys[0] = false;
                        break;
                    }
                    case SDLK_2:
                    {
                        E.keys[1] = false;
                        break;
                    }
                    case SDLK_3:
                    {
                        E.keys[2] = false;
                        break;
                    }
                    case SDLK_4:
                    {
                        E.keys[3] = false;
                        break;
                    }
                    case SDLK_q:
                    {
                        E.keys[4] = false;
                        break;
                    }
                    case SDLK_w:
                    {
                        E.keys[5] = false;
                        break;
                    }
                    case SDLK_e:
                    {
                        E.keys[6] = false;
                        break;
                    }
                    case SDLK_r:
                    {
                        E.keys[7] = false;
                        break;
                    }
                    case SDLK_a:
                    {
                        E.keys[8] = false;
                        break;
                    }
                    case SDLK_s:
                    {
                        E.keys[9] = false;
                        break;
                    }
                    case SDLK_d:
                    {
                        E.keys[10] = false;
                        break;
                    }
                    case SDLK_f:
                    {
                        E.keys[11] = false;
                        break;
                    }
                    case SDLK_z:
                    {
                        E.keys[12] = false;
                        break;
                    }
                    case SDLK_x:
                    {
                        E.keys[13] = false;
                        break;
                    }
                    case SDLK_c:
                    {
                        E.keys[14] = false;
                        break;
                    }
                    case SDLK_v:
                    {
                        E.keys[15] = false;
                        break;
                    }
                    default:
                    {
                        break;
                    }
                }
                break;
            }
            default:
            {
                break;
            }

        }
    }
}