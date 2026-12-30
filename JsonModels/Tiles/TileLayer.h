#pragma once
#include <string>
#include <nlohmann/json.hpp>
#include <vector>

using json = nlohmann::json;

class TileLayer {
    public:
        int id, height, width, opacity, x, y;
        std::vector<int> data;
        std::string name, type;
};

static void to_json(json& j, const TileLayer& tl) {
    j = json{
        {"id", tl.id},
        {"height", tl.height},
        {"width", tl.width},
        {"opacity", tl.opacity},
        {"x", tl.x},
        {"y", tl.y},
        {"data", tl.data},
        {"name", tl.name},
        {"type", tl.type} 
    };
}

static void from_json(const json& j, TileLayer& tl) {
    j.at("id").get_to<int>(tl.id);
    j.at("height").get_to<int>(tl.height);
    j.at("width").get_to<int>(tl.width);
    j.at("opacity").get_to<int>(tl.opacity);
    j.at("x").get_to<int>(tl.x);
    j.at("y").get_to<int>(tl.y);
    j.at("data").get_to<std::vector<int>>(tl.data);
    j.at("name").get_to<std::string>(tl.name);
    j.at("type").get_to<std::string>(tl.type);
}