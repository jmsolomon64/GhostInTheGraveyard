#include "Room.h"

// ===== Constructors =====
Room::Room(TileMap tilemap) : tileMap(tilemap) { }

Room::~Room() {
    for(auto layer : this->roomObjects) {
        for(auto obj : layer) {
            if(obj != nullptr) delete obj;
        }
    }
}

// ===== Initialization ======
void Room::LoadMapObjects() {
    for(int layer = LevelLayers::LvlBackground; layer < this->tileMap.layers.size(); layer++) {
        TileLayer& data = this->tileMap.layers.at(layer);
        int row = 0;
        int col = 0;
        Print("layer", layer);
        for(int id : data.data) {
            if(col % data.width == 0 && col != 0) row++;
            if(id > 0) {
                GameObject* o = this->CreateMapObject(id, col, row, data);
                this->roomObjects.at(layer).push_back(o);
            }
            col++;
        } 
    }
}

//===== Maintenance =====
vector<GameObject*>& Room::GetObjects(int layer) { return this->roomObjects.at(layer); }

// ===== Private Methods =====
GameObject* Room::CreateMapObject(int id, int col, int row, TileLayer& layer) {
    TileSet& set = this->tileMap.GetTilesetForId(id);
    SDL_FRect dest = this->GetDestinationRect(id, col, row, layer, set);
    SDL_FRect src = set.CreateSourceRect(id);
    Print("dest", dest);
    return new GameObject(dest, src, set.getTexture());
}

SDL_FRect Room::GetDestinationRect(int id, int col, int row, TileLayer& layer, TileSet& set) {
    return SDL_FRect {
        .x = col % layer.width * TILESIZE,
        .y = row * TILESIZE,
        .w = TILESIZE, .h = TILESIZE 
    };
}