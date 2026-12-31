#include "Controller.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_scancode.h>

KeyboardController::KeyboardController(SDLState& state) : Controller(state) { }
KeyboardController::~KeyboardController() { Print("Destructor", "So long from keyboard controller"); }

void KeyboardController::ReadInput() {
    SDL_Event event {0};
    while(SDL_PollEvent(&event) && !this->shouldQuit) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                this->shouldQuit = true;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                this->HandleWindowResize(event.window);
                break;
            case SDL_EVENT_KEY_DOWN:
                this->ReadInput(event, true);
                break;
            case SDL_EVENT_KEY_UP:
                this->ReadInput(event, false);
                break;
        }
    }
}

void KeyboardController::ReadInput(SDL_Event& event, bool pressed) {
    switch(event.key.scancode) {
        case SDL_SCANCODE_W:
        case SDL_SCANCODE_UP:
            this->Up = pressed;
            break;
        case SDL_SCANCODE_S:
        case SDL_SCANCODE_DOWN:
            this->Down = pressed;
            break;
        case SDL_SCANCODE_A:
        case SDL_SCANCODE_LEFT:
            this->Left = pressed;
            break;
        case SDL_SCANCODE_D:
        case SDL_SCANCODE_RIGHT:
            this->Right = pressed;
            break;
        default:
            Print("Undefined Input", event.key.scancode);
            break;
    }    
}