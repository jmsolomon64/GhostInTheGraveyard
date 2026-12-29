#include "Obstacle.h"
#include "../Utilities/Render.h"
#include <SDL3/SDL_rect.h>

bool Obstacle::HasCollided(const Collider& collider) { return this->Collision.HasCollided(collider); }

//TODO: Need to fix this
SDL_FRect Obstacle::GetColliderDestRect(const SDL_FRect& viewport, const SDL_FRect& dest) {
    vec2 position(
        dest.x + this->Collision.Rectangle.x,
        dest.y + this->Collision.Rectangle.y
    );
    vec2 size(
        this->Collision.Rectangle.w,
        this->Collision.Rectangle.h
    );
    return GetDestination(position, size, viewport);
}

void Obstacle::SetColliderShape(const SDL_FRect shape) { this->Collision.Rectangle = shape; }

#ifdef ObstacleTest
#include <iostream>

int main() {
    Obstacle o;
    std::cout << "Testing default constructor for GameObject\n";
    assert(o.Position.x == 0);
    assert(o.Position.y == 0);
    assert(o.Size.x == TILESIZE);
    assert(o.Size.y == TILESIZE);
    std::cout << "constructor for GameObject passed!\n";

    //TODO: Collision test
    std::cout << "Testing GetColliderDestRect\n";
    // In theory this collision is under the sprite to the right
    float w = TILESIZE - 5;
    float h = TILESIZE - 4;
    SDL_FRect collision = SDL_FRect {
        .x = TILESIZE, 
        .y = TILESIZE,
        .w = w, .h = h
    };
    o.SetColliderShape(collision);
    SDL_FRect dest = o.GetDestinationRect(VIEWPORT);
    SDL_FRect answer = o.GetColliderDestRect(VIEWPORT, dest);
    std::cout << answer.x  << '\n';
    assert(answer.x - VIEWPORT_OFFSET == TILESIZE );
    assert(answer.y == TILESIZE - VIEWPORT_OFFSET);
    assert(answer.w == w);
    assert(answer.h == h);


    //TODO: Collision move test
}

#endif