#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

struct SpriteLayer {
    std::string name, blendMode;
    int opacity;
};

static void to_json(json& j, const SpriteLayer& sl) {
    j = json{
        {"name", sl.name},
        {"blendMode", sl.blendMode},
        {"opacity", sl.opacity}
    };
}

static void from_json(const json& j, SpriteLayer& sl) {
    j.at("name").get_to(sl.name);
    j.at("blendMode").get_to(sl.blendMode);
    j.at("opacity").get_to(sl.opacity);
}