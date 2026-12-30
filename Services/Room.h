#pragma once
#include "../JsonModels/Tiles/TileMap.h"
#include "../Components/GameObject.h"
#include "../Constants.h"
#include <SDL3/SDL_rect.h>
#include <vector>

using namespace std;

/**
 * @brief Since rooms will be independent of one another, they have their own map
 * Texture is given from Level since level is responsible for it
 */
class Room {
    /** @brief Contains data about the room itself */
    TileMap tileMap;
    /** @brief All renderable objects in the room */
    array<vector<GameObject*>, LevelLayers::LvlLayerCount> roomObjects; // pointer because they could be other types

    SDL_FRect GetDestinationRect(int id, int col, int row, TileSet& set);
    public:
        Room(TileMap tileMap);
        /**@ brief Populates roomObjects with contents from tileMap */
        void LoadMapObjects();
};