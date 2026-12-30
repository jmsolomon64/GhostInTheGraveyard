#pragma once
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class TileSet {
    public:
        int columns, firstgid, spacing;
        int imageheight, imagewidth, margin, tilecount;
        float tileheight, tilewidth;
        std::string image, name;
        SDL_Texture* getTexture() { return this->texture; }
        void setTexture(SDL_Texture* tex) { this->texture = tex; }
        
        SDL_FRect CreateSourceRect(int id) {
            return SDL_FRect {
                .x = (id - this->firstgid) % this->columns * this->tilewidth,
                .y = (id - this->firstgid) / this->columns * this->tileheight,
                .w = this->tilewidth, .h = this->tileheight
            };
        }
    private:
        SDL_Texture* texture;
};

static void to_json(json& j, const TileSet& ts) {
    j = json{
        {"columns", ts.columns},
        {"firstgid", ts.firstgid},
        {"spacing", ts.spacing},
        {"imageheight", ts.imageheight},
        {"imagewidth", ts.imagewidth},
        {"margin", ts.margin},
        {"tilecount", ts.tilecount},
        {"tileheight", ts.tileheight},
        {"tilewidth", ts.tilewidth},
        {"image", ts.image},
        {"name", ts.name}
    };
}

static void from_json(const json& j, TileSet& ts) {
    j.at("columns").get_to<int>(ts.columns);
    j.at("firstgid").get_to<int>(ts.firstgid);
    j.at("spacing").get_to<int>(ts.spacing);
    j.at("imageheight").get_to<int>(ts.imageheight);
    j.at("imagewidth").get_to<int>(ts.imagewidth);
    j.at("margin").get_to<int>(ts.margin);
    j.at("tilecount").get_to<int>(ts.tilecount);
    j.at("tileheight").get_to<float>(ts.tileheight);
    j.at("tilewidth").get_to<float>(ts.tilewidth);
    j.at("image").get_to<std::string>(ts.image);
    j.at("name").get_to<std::string>(ts.name);
} 