#pragma once
#include <SDL3/SDL_rect.h>

const static float TILESIZE = 32;
const static float VIEWPORT_OFFSET = TILESIZE * 10;

static int WINDOW_WIDTH = 800;
static int WINDOW_HEIGHT = 600;
static int LOG_WIDTH = WINDOW_WIDTH;
static int LOG_HEIGHT = WINDOW_HEIGHT;

const static SDL_FRect VIEWPORT = SDL_FRect {
    .x = 10, .y = 20, 
    .w = TILESIZE * 10,
    .h = TILESIZE * 10
};

/** @brief This is subject to change */
enum GameState {
    INIT,
    MAIN_MENU,
    PLAYING,
    GAMEOVER
};

/** @brief Each render layer for the level */
enum LevelLayers {
    /** @brief Expect the base of the tile map to be here, walls included */
    LvlBackground,
    /** @brief Expect collidable/interactable objects to be here */
    LvlProp,
    /** @brief Expect player, NPCs, and enemies to be here */
    LvlActor,
    /** @brief Expect effects like fog and shit to be here idk */
    LvlForeground,
    /** @brief Putting this here in case layer size changes down the road, 
     * this will always be at the bottom
     */
    LvlLayerCount
};