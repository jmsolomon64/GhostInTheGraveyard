#pragma once
#include <SDL3/SDL_rect.h>
#include <glm/ext/vector_float2.hpp>
#include <string>
#include <nlohmann/json.hpp>
#include "../../Utilities/JsonConvert.h"

using json = nlohmann::json;

struct SpriteFrame {
    SDL_FRect frame, spriteSourceSize;
    glm::vec2 sourceSize;
    bool rotated, trimmed;
    int duration; 
};

static void to_json(json& j, const SpriteFrame& sf) {
    j = json{
        {"frame", sf.frame},
        {"spriteSourceSize", sf.spriteSourceSize},
        {"sourceSize", sf.sourceSize},
        {"rotated", sf.rotated},
        {"trimmed", sf.trimmed},
        {"duration", sf.duration}
    };
}

static void from_json(const json& j, SpriteFrame& sf) {
    j.at("frame").get_to(sf.frame);
    j.at("spriteSourceSize").get_to(sf.spriteSourceSize);
    j.at("sourceSize").get_to(sf.sourceSize);
    j.at("rotated").get_to(sf.rotated);
    j.at("trimmed").get_to(sf.trimmed);
    j.at("duration").get_to(sf.duration);
}