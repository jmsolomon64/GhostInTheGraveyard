#include "SDLState.h"
#include "Constants.h"
#include "./Input/Controller.h"
#include "./Services/Level.h"
#include "./Utilities/DebugOutput.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_timer.h>
#include <glm/ext/vector_float2.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/glm.hpp>
#include <string>

// static int MAX_SPEED = 15;
// static int SPEED = 750;

int main(int argc, char* argv[]) {
    GameState gState = GameState::INIT;
    SDLState sdlState(WINDOW_WIDTH, WINDOW_HEIGHT, LOG_WIDTH, LOG_HEIGHT);

    Controller* controls = new KeyboardController(sdlState);

    std::string tileMap = "./Test.json";
    Level level(sdlState);
    level.LoadTileMap(tileMap);
    level.LoadRoomObjects();

    // This should be removed when player class is made
    glm::vec2 maxSpeed(50, 50);
    glm::vec2 velocity(0, 0);
    glm::vec2 acceleration(35,35);
    glm::vec2 initPosition = sdlState.GetViewportPosition();

    // UI Initialization here
    gState = GameState::PLAYING;
    bool isRunning = true;
    Uint64 prevTime = SDL_GetTicks();
    while(isRunning) {
        Uint64 nowTime = SDL_GetTicks();
        float deltaTime = (nowTime - prevTime) / 1000.0f;
        controls->ReadInput();
        isRunning = !controls->WasQuitRequested();

        glm::vec2 direction(0,0);
        if (controls->UpPressed()) {
            Print("Input", "up pressed");
            direction.y = -1;
        }
        if (controls->RightPressed()) {
            Print("Input", "right pressed");
            direction.x = 1;
        }
        if (controls->DownPressed()) {
            Print("Input", "down pressed");
            direction.y = 1;

        } 
        if (controls->LeftPressed()) {
            Print("Input", "left pressed");
            direction.x = -1;
        }

        if(direction.y == 0) {
            if(velocity.y) {
                const float factor = velocity.y > 0 ? -1.5f : 1.5f;
                float amount = factor * acceleration.y * deltaTime;
                if(std::abs(velocity.y) < std::abs(amount)) {
                    velocity.y = 0;
                } else { velocity.y += amount; }
            }
        }
        if(direction.x == 0) {
            if(velocity.x) {
                const float factor = velocity.x > 0 ? -1.5f : 1.5f;
                float amount = factor * acceleration.x * deltaTime;
                if(std::abs(velocity.x) < std::abs(amount)) {
                    velocity.x = 0;
                } else { velocity.x += amount; }
            }
        }

        velocity += direction * acceleration * deltaTime;
        if(std::abs(velocity.y) > maxSpeed.y) 
            velocity.y = direction.y * maxSpeed.y;
        if(std::abs(velocity.x) > maxSpeed.x) 
            velocity.x = direction.x * maxSpeed.x;

        glm::vec2 position = sdlState.GetViewportPosition();
        position += velocity * deltaTime;
        sdlState.UpdateViewportPosition(position);

        SDL_RenderClear(sdlState.Renderer);
        level.Draw();
        prevTime = nowTime;
    }

    delete controls;
}