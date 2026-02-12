#include "game/cardDeck.h"
#include <algorithm>
#include <random>

void CardDeck::Setup()
{
    LoadCardTextures();
    CreateCardSprites();
    currentIndex = cards.size();
}

void CardDeck::LoadCardTextures()
{
    // For now, load one texture 52 times
    // Later: load all unique card textures
    // Texture2D aceClubs = LoadTexture("assets/ace_clubs.png");
    
    // for (int i = 0; i < 52; i++) {
    //     cardTextures.push_back(aceClubs);
    // }

    cardBackTexture = LoadTexture("assets/back.png");
    
    const char* suits[] = {"clubs"};
    // const char* suits[] = {"clubs", "hearts", "diamonds", "spades"};
    const char* ranks[] = {"ace", "6", "7", "8", "9", "10", "jack", "queen", "king"};
    
    for (const auto& suit : suits) {
        for (const auto& rank : ranks) {
            std::string path = std::string("assets/") + rank + "_" + suit + ".png";
            cardTextures.push_back(LoadTexture(path.c_str()));
        }
    }
}

void CardDeck::CreateCardSprites()
{
    std::vector<CardSprite> tmp;
    for (int i = 0; i < 9; i++) {
        // Initial position doesn't matter - will be set when dealt
        tmp.emplace_back(cardTextures[i], cardBackTexture, Vector2{0, 0}, 0.0f, 1.0f);
        // cards.emplace_back(cardTextures[i], Vector2{0, 0}, 0.0f);
    }

    for (int i = 0; i < 4; i++)
    {
        cards.insert(cards.end(), tmp.begin(), tmp.end());
    }
}

void CardDeck::Shuffle()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::shuffle(cards.begin(), cards.end(), gen);
    currentIndex = cards.size();  // Reset to full deck
}

CardSprite* CardDeck::DrawCard()
{
    if (currentIndex <= 0) {
        return nullptr;  // Deck is empty
    }
    
    currentIndex--;
    return &cards[currentIndex];
}

void CardDeck::ReturnCard(CardSprite* card)
{
    // For simplicity, cards stay in the vector
    // Just increment the index to make them available again
    if (currentIndex < cards.size()) {
        currentIndex++;
    }
}

void CardDeck::ReplenishDeck()
{
    currentIndex = cards.size();
}

void CardDeck::Cleanup()
{
    for (auto& tex : cardTextures) {
        UnloadTexture(tex);
    }
    cardTextures.clear();
    cards.clear();
}