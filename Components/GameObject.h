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
    GameObject(SDL_FRect dest);
    GameObject(SDL_FRect dest, SDL_FRect src, SDL_Texture* texture);
    /** @brief contains data on where to render the texture to on screen */
    SDL_FRect WorldLocationRect;
    /** @brief contains reference to texture for object, this object is not responsible for deleting texture from heap */
    SDL_Texture* Texture;
    /** @brief contains data on where from the texture to render from */
    SDL_FRect SourceRect;
    /** @brief create rect representing dimmensions of rect that should be rendered onto the screen */
    virtual SDL_FRect GetDestinationRect(const SDL_FRect& viewport); 
    static bool IsVisible(const SDL_FRect& dest, const SDL_FRect& viewport, const float offset);
};
