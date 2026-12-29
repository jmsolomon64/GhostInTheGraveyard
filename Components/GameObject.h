#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_rect.h>
#include <glm/vec2.hpp>
#include <cassert>
#include <iostream>
#include "../SDLState.h"
#include "../Constants.h"

using namespace glm;

/** @brief Base type for an object that will render on the screen */
struct GameObject {
    GameObject();

    /** @brief top left corener of the objects position in the game world */
    vec2 Position;
    /** @brief size of sprite where x is width and y is height */
    vec2 Size;
    /** @brief contains reference to texture for object, this object is not responsible for deleting texture from heap */
    SDL_Texture* Texture;
    /** @brief create rect representing dimmensions of rect that should be rendered onto the screen */
    virtual SDL_FRect GetDestinationRect(const SDL_FRect& viewport); 
    static bool IsVisible(const SDL_FRect& dest, const SDL_FRect& viewport, const float offset);
};
