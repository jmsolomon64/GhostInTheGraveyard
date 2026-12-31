#pragma once
#include <SDL3/SDL_rect.h>
#include "../Utilities/DebugOutput.h"

using namespace glm;

static SDL_FRect GetDestination(const SDL_FRect& rect, const SDL_FRect& viewport) {
    return SDL_FRect {
        .x = rect.x - viewport.x,
        .y = rect.y - viewport.y,
        .w = rect.w, .h = rect.h
    };
}