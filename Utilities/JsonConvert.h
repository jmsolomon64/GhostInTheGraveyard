#pragma once
#include <SDL3/SDL_rect.h>
#include <fstream>
#include <glm/ext/vector_float2.hpp>
#include <iostream>
#include <stdexcept>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

template<typename T>
static void GetJsonFromFile(std::string& path, T& target) {
    std::cout << "Loading Json from " << path << '\n';
    std::ifstream file;
    file.open(path);
    if(!file) 
        throw new std::runtime_error("Failed to open file: " + path);

    json data(json::parse(file));
    data.get_to<T>(target);
    std::cout << "File successfully parsed to Json\n";
}

namespace glm {
    static void to_json(json& j, const glm::vec2& v) {
        j = json{
            {"w", v.x},
            {"h", v.y}
        };
    }

    static void from_json(const json& j, glm::vec2& v) {
        j.at("w").get_to(v.x);
        j.at("h").get_to(v.y);
    }
}

static void to_json(json& j, const SDL_FRect& r) {
    j = json{
        {"x", r.x},
        {"y", r.y},
        {"w", r.w},
        {"h", r.h}
    };
}

static void from_json(const json& j, SDL_FRect& r) {
    j.at("x").get_to(r.x);
    j.at("y").get_to(r.y);
    j.at("h").get_to(r.h);
    j.at("w").get_to(r.w);
}