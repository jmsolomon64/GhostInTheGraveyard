#include "Room.h"
#include <SDL3/SDL_rect.h>

Room::Room(TileMap tilemap) : tileMap(tilemap) { }

void Room::LoadMapObjects() {
    for(int layer = LevelLayers::LvlBackground; layer < this->tileMap.layers.size(); layer++) {
        TileLayer& data = this->tileMap.layers.at(layer);
        int row = 0;
        int col = 0;
        for(int id : data.data) {
            if(col % data.width == 0 && col != 0) row++;

            TileSet& set = this->tileMap.GetTilesetForId(id);
            SDL_FRect dest = this->GetDestinationRect(id, col, row, set);
            SDL_FRect src = set.CreateSourceRect(id);

            col++;
        } 
        //Single layer is array of IDs leading back to spot in tileset
        //There are multiple tilesets that could be used in a single array
        //which one is used is determined by tile set's firstgid property
    }
}

SDL_FRect Room::GetDestinationRect(int id, int col, int row, TileLayer& layer) {
    return SDL_FRect {
        .x = static_cast<float>(col % layer.width * layer.height),
        .y = static_cast<float>() 
    };
}