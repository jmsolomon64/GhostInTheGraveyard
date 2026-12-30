#include "SDLState.h"
#include "Constants.h"
#include "./Services/Level.h"
#include <SDL3/SDL_events.h>
#include <string>

int main(int argc, char* argv[]) {
    GameState gState = GameState::INIT;
    SDLState sdlState(WINDOW_WIDTH, WINDOW_HEIGHT, LOG_WIDTH, LOG_HEIGHT);

    // Initialize Controls here

    std::string tileMap = "./Test.json";
    Level level(sdlState);
    level.LoadTileMap(tileMap);
    level.LoadRoomObjects();

    // UI Initialization here
    gState = GameState::PLAYING;
    bool isRunning = true;
    while(isRunning) {
        // Handle input
        SDL_Event event { 0};
        while (SDL_PollEvent(&event)) {
            switch(event.type) {
                case SDL_EVENT_QUIT:
                    isRunning = false;
            }
        }

        level.Draw();

    }
}