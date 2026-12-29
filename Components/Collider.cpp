#include "Collider.h"

Collider::Collider() {
    Rectangle = SDL_FRect {
        .x = 0, .y = 0,
        .w = TILESIZE,
        .h = TILESIZE
    };
}

Collider::Collider(const SDL_FRect rect) { this->Rectangle = rect; }

bool Collider::HasCollided(const Collider& collider) {
    return SDL_HasRectIntersectionFloat(&this->Rectangle, &collider.Rectangle);
}

#ifdef ColliderTest
#include <iostream>
#include <cassert>

int main() {
    std::cout << "Testing  default constructor\n";
    Collider c;
    assert(c.Rectangle.x == 0);
    assert(c.Rectangle.y == 0);
    assert(c.Rectangle.w == TILESIZE);
    assert(c.Rectangle.h == TILESIZE);
    std::cout << "default constructor passed!\n";

    std::cout << "Testing rectangle constructor\n";
    float x = 5;
    float y = 10;
    SDL_FRect intersect = SDL_FRect {
        .x = x, .y = y,
        .w = TILESIZE,
        .h = TILESIZE
    };
    Collider in(intersect);
    assert(in.Rectangle.x == x);
    assert(in.Rectangle.y == y);
    assert(in.Rectangle.w == TILESIZE);
    assert(in.Rectangle.h == TILESIZE);
    std::cout << "rectangle constructor passed!\n";

    std::cout << "Testing HasCollided true\n";
    
    assert(c.HasCollided(in));
    std::cout << "HasCollided true passed!\n";

    std::cout << "Testing HasCollided false\n";
    SDL_FRect nonIntersect = SDL_FRect {
        .x = TILESIZE + 5,
        .y = TILESIZE + 5,
        .w = TILESIZE,
        .h = TILESIZE
    };
    Collider out(nonIntersect);
    assert(!c.HasCollided(out));
    std::cout << "HasCollided false passed!\n";
}

#endif