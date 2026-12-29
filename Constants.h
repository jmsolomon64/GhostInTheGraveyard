#pragma once
#include <SDL3/SDL_rect.h>

const static int TILESIZE = 32;
const static float VIEWPORT_OFFSET = TILESIZE * 10;

const static SDL_FRect VIEWPORT = SDL_FRect {
    .x = 10, .y = 20, 
    .w = TILESIZE * 10,
    .h = TILESIZE * 10
};