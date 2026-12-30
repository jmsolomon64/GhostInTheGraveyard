#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

struct SpriteFrameTag {
    std::string name, direction, color;
    int from, to;
};

static void to_json(json& j, const SpriteFrameTag& ft) {
    j = json{
        {"name", ft.name},
        {"from", ft.from},
        {"to", ft.to},
        {"direction", ft.direction},
        {"color", ft.color}
    };
}

static void from_json(const json& j, SpriteFrameTag& ft) {
    j.at("name").get_to(ft.name);
    j.at("from").get_to(ft.from);
    j.at("to").get_to(ft.to);
    j.at("direction").get_to(ft.direction);
    j.at("color").get_to(ft.color);
}