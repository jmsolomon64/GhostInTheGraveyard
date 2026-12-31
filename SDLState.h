#pragma once
#include "Utilities/DebugOutput.h"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_messagebox.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <glm/ext/vector_float2.hpp>
#include <glm/vec2.hpp>
#include <stdexcept>

struct SDLState {
    SDL_Window* Window;
    SDL_Renderer* Renderer;
    int Width, Height, LogW, LogH;
    SDL_FRect MapViewport;

    /**
     * @brief Initializes SDL subsystems, creates window and renderer with correct aspect ratio, and initializes the viewport
     * @param width window width
     * @param height window height
     * @param logW aspect ratio width
     * @param logH aspect ratio height
     */
    SDLState(int width, int height, int logW, int logH) : Width(width), Height(height), LogW(logW), LogH(logH) {
        //Initialize the video subsytem for SDL with basic error handling
        if(!SDL_Init(SDL_INIT_VIDEO)) error();

        //Create window
        this->Window = SDL_CreateWindow("Proof of Concept", this->Width, this->Height, SDL_WINDOW_RESIZABLE);
        if(!this->Window) error();

        // Create Renderer
        this->Renderer = SDL_CreateRenderer(this->Window, nullptr);
        if(!this->Renderer) error();
        SDL_SetRenderVSync(this->Renderer, 1);

        // Configure Presentation
        // This will retain aspect ratio regardless of what size window is
        SDL_SetRenderLogicalPresentation(this->Renderer, this->LogW, this->LogH, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        this->InitializeViewPort();

        Print("SDLState", "Constructed");
    }
    /** @brief Gets vec2 representing top left corner of viewport */
    glm::vec2 GetViewportPosition() {
        return glm::vec2(
            this->MapViewport.x,
            this->MapViewport.y
        );
    }
    /**
     * @brief Moves top left corner of viewport to given position
     * @param position where the top left corner of the viewport should be
     */
    void UpdateViewportPosition(glm::vec2& position) {
        this->MapViewport.x = position.x;
        this->MapViewport.y = position.y;
    }

    private:
        void InitializeViewPort() {
            this->MapViewport = {
                .x = 0, .y = 0,
                .w = static_cast<float>(this->LogW),
                .h = static_cast<float>(this->LogH)
            };
        }

        void cleanup() {
            SDL_DestroyRenderer(this->Renderer); //Since this is attached to window it gets destroyed first
            SDL_DestroyWindow(this->Window);
            SDL_Quit(); //Close any SDL subsystems that are open
        }

        void error() {
            std::string message = SDL_GetError();
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "oof", message.c_str(), this->Window);
            this->cleanup();
            throw std::runtime_error(message);
        }
};