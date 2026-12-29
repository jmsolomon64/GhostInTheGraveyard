#include "GameObject.h"
#include "../Utilities/Render.h"

GameObject::GameObject() {
    Position = vec2(0, 0);
    Size = vec2(TILESIZE, TILESIZE);
    SDL_FRect Destination;
}

SDL_FRect GameObject::GetDestinationRect(const SDL_FRect& viewport) {
    return GetDestination(this->Position, this->Size, viewport);
}

bool GameObject::IsVisible(const SDL_FRect& dest, const SDL_FRect& viewport, const float offset = VIEWPORT_OFFSET) {
    bool isVisible = false;
    SDL_FRect offsetView = SDL_FRect {
        .x = viewport.x - offset,
        .y = viewport.y - offset,
        .w = viewport.w + offset,
        .h = viewport.h + offset
    };
    isVisible = SDL_HasRectIntersectionFloat(&offsetView, &dest);
    return isVisible;
}

#ifdef GameObjTest
int main() {
    GameObject o;
    std::cout << "Testing default constructor for GameObject\n";
    assert(o.Position.x == 0);
    assert(o.Position.y == 0);
    assert(o.Size.x == TILESIZE);
    assert(o.Size.y == TILESIZE);
    std::cout << "constructor for GameObject passed!\n";

    std::cout << "Testing GetDestinationRect";
    
    SDL_FRect r = o.GetDestinationRect(VIEWPORT);
    assert(r.x == -10); // player has moved to the right, shifting that object to the left
    assert(r.y == -20); // player has moved up, shifting that object downwards
    assert(r.w == TILESIZE); // width shouldn't have changed
    assert(r.h == TILESIZE); // height shouldn't have changed
    std::cout << "GetDestinationRect passed!\n";

    std::cout << "Testing IsVisible\n";
    assert(GameObject::IsVisible(r, VIEWPORT));
    std::cout << "IsVisible passed!\n";
}
#endif