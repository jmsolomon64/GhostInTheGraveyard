#pragma once
#include "SpriteFrame.h"
#include "SpriteMetadata.h"
#include <SDL3/SDL_render.h>
#include <cstddef>
#include <map>
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

struct SpriteSheet {
    std::map<std::string, SpriteFrame> frames;
    SpriteMetadata meta;
    SDL_Texture* texture;
};

static void to_json(json& j, const SpriteSheet& ss) {
    j = json{
        {"frames", ss.frames},
        {"meta", ss.meta}
    };
}

static void from_json(const json& j, SpriteSheet& ss) {
    j.at("frames").get_to(ss.frames);
    j.at("meta").get_to(ss.meta);
}