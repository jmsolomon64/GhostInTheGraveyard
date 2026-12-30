#include "Level.h"
#include <SDL3/SDL_render.h>
#include <stdexcept>


// ===== Constructors =====
Level::Level(SDLState& state) : state(state) { }
Level::~Level() {
    for(auto texture : textures) {
        if(texture.second != nullptr) 
            delete texture.second;
    }
}
// ===== Initialization =====
void Level::LoadLevel(string& filepath) {
    throw std::runtime_error("Not implemented");
}

void Level::LoadTileMap(string& filepath) {
    TileMap map;
    GetJsonFromFile(filepath, map);

    for(auto& ts : map.tilesets)
        this->LoadTileSetTexture(ts);

    this->rooms.push_back(map);
}

// ====== Maintainance =====
void Level::Update(float deltaTime) {
    throw std::runtime_error("Not implemented");
}

void Level::Draw(float deltaTime) {
    
}

// ===== Private Method Definitions =====
void Level::LoadTileSetTexture(TileSet& ts) {
    SDL_Texture* tex = this->FindLoadedTexture(ts.image);
    if(tex == nullptr) {
        tex = loadTexture(this->state.Renderer, ts.image);
        this->textures[ts.image] = tex;
    }
    ts.setTexture(tex);
}

SDL_Texture* Level::FindLoadedTexture(string& filepath) {
    if(this->textures.find(filepath) != textures.end()) 
        return textures.at(filepath);
    return nullptr;
}