#pragma once
#include "Collider.h"
#include "GameObject.h"
#include <SDL3/SDL_rect.h>
#include <glm/vec2.hpp>

using namespace glm;

/** @brief Represents a collidable, non-interactive object in the gameworld */
class Obstacle : public GameObject {
    Collider Collision;
    public:
        /** @brief Checks if object has been collided with by given collider */
        bool HasCollided(const Collider& collider);
        /**
         * @brief Since collider assumes 0,0 is the top left of the sprite it belongs to, 
         *      obstacle needs to account for colliders position in space
         * @param viewport what can be seen currently
         * @param dest where the sprite currently sits on the screen
         */
        virtual SDL_FRect GetColliderDestRect(const SDL_FRect& viewport, const SDL_FRect& dest);

        void SetColliderShape(const SDL_FRect shape); 
};