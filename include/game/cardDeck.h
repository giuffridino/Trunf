#pragma once
#include "raylib.h"
#include "rendering/cardSprite.h"
#include <vector>

class CardDeck
{
    public:
        void Setup();
        void Shuffle();
        void Cleanup();

        CardSprite* DrawCard();
        void ReturnCard(CardSprite* card);
        void ReplenishDeck();
        int GetRemainingCards() const { return currentIndex; }

    // private:
        std::vector<Texture2D> cardTextures;  // All 52 textures
        std::vector<CardSprite> cards;        // All 52 card sprites
        Texture2D cardBackTexture;
        int currentIndex = 0;                 // Next card to draw (deck top)
        
        void LoadCardTextures();
        void CreateCardSprites();
};

