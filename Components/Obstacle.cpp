#include "Obstacle.h"
#include "../Utilities/Render.h"
#include <SDL3/SDL_rect.h>


//TODO: Going to wait to continue this class until after I can create a tile map with the base class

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
#include <string>
#include "../Utilities/DebugOutput.h"

int main() {
    Obstacle o;
    StartTest("Default Constructor");
    Print("o.Position", o.Position);
    assert(o.Position.x == 0);
    assert(o.Position.y == 0);
    Print("o.Size", o.Size);
    assert(o.Size.x == TILESIZE);
    assert(o.Size.y == TILESIZE);
    EndTest("Default Constructor");

    //TODO: Collision test
    StartTest("GetColliderDestRect");
    // In theory this collision is under the sprite to the right
    float w = TILESIZE - 5;
    float h = TILESIZE - 4;
    SDL_FRect collision = SDL_FRect {
        .x = TILESIZE, 
        .y = TILESIZE,
        .w = w, .h = h
    };
    Print("collision", collision);
    o.SetColliderShape(collision);
    SDL_FRect dest = o.GetDestinationRect(VIEWPORT);
    Print("dest", dest);
    SDL_FRect answer = o.GetColliderDestRect(VIEWPORT, dest);
    Print("answer", answer);
    assert(answer.x - VIEWPORT_OFFSET == TILESIZE );
    assert(answer.y == TILESIZE - VIEWPORT_OFFSET);
    assert(answer.w == w);
    assert(answer.h == h);
    //TODO: Collision move test
}

#endif