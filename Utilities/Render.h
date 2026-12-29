#pragma once
#include <SDL3/SDL_rect.h>
#include <glm/vec2.hpp>

using namespace glm;

//TODO: Reconsider this and make sure that it works properly
static SDL_FRect GetDestination(const vec2& position, const vec2& size, const SDL_FRect& viewport) {
    return SDL_FRect {
        .x = position.x - viewport.x,
        .y = position.y - viewport.y,
        .w = size.x, .h = size.y
    };
}