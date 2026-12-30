#pragma once
#include "../JsonModels/Tiles/TileMap.h"
#include "../Components/GameObject.h"
#include "../Constants.h"
#include "../Utilities/DebugOutput.h"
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
    /**
     * @brief Create an object from tilemap data
     * @param id tile set Id
     * @param col current column in the map grid
     * @param row current row in the map grid
     * @param layer layer of tile map that is being consumed
     * @return GameObject* 
     */
    GameObject* CreateMapObject(int id, int col, int row, TileLayer& layer);
    /**
     * @brief Create rectangle representing game object's transform 
     * @param id tile set Id
     * @param col current column in the map grid
     * @param row current row in the map grid
     * @param layer layer of tile mpa that is being consumed
     * @param set tile set containing id
     * @return SDL_FRect 
     */
    SDL_FRect GetDestinationRect(int id, int col, int row, TileLayer& layer, TileSet& set);
    public:
        Room(TileMap tileMap);
        /** @brief Responsible for deleting game object pointers for room */
        ~Room();
        /**@ brief Populates roomObjects with contents from tileMap */
        void LoadMapObjects();
        /**
         * @brief Get objects for room from a specific layer
         * @param layer which layer to get objects from
         * @return vector<GameObject*>& 
         */
        vector<GameObject*>& GetObjects(int layer);
};