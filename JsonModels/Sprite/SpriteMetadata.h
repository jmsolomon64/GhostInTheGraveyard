#pragma once
#include "FrameTag.h"
#include "SpriteLayer.h"
#include "../../Utilities/JsonConvert.h"
#include <glm/ext/vector_float2.hpp>
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

struct SpriteMetadata {
    std::string app, version, image, format, scale;
    glm::vec2 size;
    std::vector<SpriteFrameTag> frameTags;
    std::vector<SpriteLayer> layers;
};

static void to_json(json& j, const SpriteMetadata& sm) {
    j = json{
        {"app", sm.app},
        {"version", sm.version},
        {"image", sm.image},
        {"format", sm.format},
        {"scale", sm.scale},
        {"size", sm.size},
        {"frameTags", sm.frameTags},
        {"layers", sm.layers},
    };
}

static void from_json(const json& j, SpriteMetadata& sm) {
    j.at("app").get_to(sm.app);
    j.at("version").get_to(sm.version);
    j.at("image").get_to(sm.image);
    j.at("format").get_to(sm.format);
    j.at("scale").get_to(sm.scale);
    j.at("size").get_to(sm.size);
    j.at("frameTags").get_to(sm.frameTags);
    j.at("layers").get_to(sm.layers);
}