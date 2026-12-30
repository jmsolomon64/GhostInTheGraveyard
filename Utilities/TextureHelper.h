#pragma once
#include <SDL3_image/SDL_image.h>
#include <SDL3/SDL_render.h>
#include <filesystem>
#include <stdexcept>
#include <string>

static SDL_Texture* loadTexture(SDL_Renderer* renderer, const std::string& filePath) {
    if(!std::filesystem::exists(filePath)) throw new std::runtime_error("Failed to find texture image");
    SDL_Texture* tex = IMG_LoadTexture(renderer, filePath.c_str());
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST); //This keeps pixel art cleaned up at scale
    return tex;
}