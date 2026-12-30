#pragma once
#include <SDL3/SDL_render.h>
#include <map>
#include <string>
#include <vector>
#include "../Components/GameObject.h"
#include "../JsonModels/Tiles/TileMap.h"
#include "../JsonModels/Sprite/SpriteSheet.h"
#include "../Utilities/TextureHelper.h"
#include "../Utilities/JsonConvert.h"
#include "Room.h"

using namespace std;

/**
 * @brief Goal of this class is to hold and maintain all components for a level
 *  A level may consist of rooms, which will reference the tile maps and sprite sheets the level holds
 */
class Level {
    /** @brief Key is filepath, Contains all of the textures that have been loaded for the level */
    map<string, SDL_Texture*> textures;
    /** @brief Contains every object that can be drawn in the level */    
    vector<GameObject> levelObjects[LevelLayers::LvlLayerCount];
    /** @brief Contains all tilemaps for the level */
    vector<Room> rooms;
    /** @brief Contains all spritesheets for the level */
    //vector<SpriteSheet> sprites;
    /** @brief Contains state of SDL application */
    SDLState& state;

    /**
     * @brief Loads png texture file and sends the pointer to this->textures and to the tile set passed in
     * @param ts tile set to have texture loaded for
     */
    void LoadTileSetTexture(TileSet& ts);
    /**
     * @brief Returns presently loaded texture 
     * @param filepath source file that texture is loaded from
     * @return SDL_Texture* if loaded, nullptr if not
     */
    SDL_Texture* FindLoadedTexture(string& filepath);    
    public:
        Level(SDLState& state);
        /** @brief Unloads all textures loaded by the level */
        ~Level();
        /**
         * @brief Creates the level from a level file
         * @param filePath file that associates doors to connecting tilemaps
         */
        virtual void LoadLevel(string& filePath);
        /**
         * @brief Create a tile map from json file 
         * @param filePath json file containing TileMap data
         */
        virtual void LoadTileMap(string& filePath);
        /**
         * @brief Create a sprite sheet from json file 
         * @param filePath json file containing SpriteSheet data
         */
        //virtual void LoadSpriteSheet(string& filePath);
        /**
         * @brief Updates every level object 
         * @param deltaTime time that has elapsed since last frame
         */
        virtual void Update(float deltaTime);
        /**
         * @brief Draws every level object
         * @param deltaTime time that has elapsed since last frame
         */
        virtual void Draw(float deltaTime);
};