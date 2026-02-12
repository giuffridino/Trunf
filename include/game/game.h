#pragma once
#include "raylib.h"
#include "game/cardDealer.h"
#include "input/cardDragger.h"
#include <vector>

class Game
{
    public:
        Game() = default;
        void Start();
        void Update(float deltaTime);
        void Draw();
        void Cleanup();
    
    private:
        CardDealer dealer;
        CardDragger dragger;
};




