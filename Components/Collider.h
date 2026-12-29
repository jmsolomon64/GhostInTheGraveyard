#pragma once
#include <SDL3/SDL_rect.h>
#include "../Constants.h"


/** @brief Wrapper for SDL_FRect representing collision data  */
struct Collider {
    Collider();
    Collider(const SDL_FRect rect);
    /** @brief region representing the collider on screen, 
     * whatever consumes collision is responisble for offestting rectangle x and y coords 
     */
    SDL_FRect Rectangle;
    /**
     * @brief Determines if provider collider collided with this collider 
     * @param collider collider to check against this one
     */
    bool HasCollided(const Collider& collider);
};

