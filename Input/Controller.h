#pragma once
#include "../SDLState.h"
#include <SDL3/SDL_events.h>
#include <vector>
#include "../Utilities/DebugOutput.h"

/** @brief Represents current supported input options */
enum InputType {
    Up,
    Down,
    Left,
    Right,
    Attack,
    Interact
};

/** @brief Contains information about supported events */
struct InputEvent {
    /** @brief Which supported event happened */
    InputType Type;
    /** @brief true when it was a key down event */
    bool Pressed;

    InputEvent();
    InputEvent(bool pressed);
};

class Controller {
    protected:
        SDLState& State;
        bool Up, Down, Left, Right, Attack, Interact, shouldQuit;
        void HandleWindowResize(SDL_WindowEvent& window) {
            this->State.Width = window.data1;
            this->State.Height = window.data2;
        }
    public: 
        Controller(SDLState& state) : State(state) { this->shouldQuit = false; }
        virtual ~Controller() { Print("Desctuctor", "So long from controller"); };
        virtual void ReadInput() = 0;
        bool UpPressed() { return this->Up; }
        bool DownPressed() { return this->Down; }
        bool LeftPressed() { return this->Left; }
        bool RightPressed() { return this->Right; }
        bool AttackPressed() { return this->Attack; }
        bool InteractPressed() { return this->Interact; }
        bool WasQuitRequested() { return this->shouldQuit; }
};

class KeyboardController : public Controller { 
    public: 
        KeyboardController(SDLState& state);
        ~KeyboardController();
        void ReadInput() override;
    private:
        void ReadInput(SDL_Event& event, bool pressed);
};