#pragma once
#include "game/cardDeck.h"
#include "game/cardHand.h"

class CardDealer
{
public:
    void Initialize();
    void Update(float deltaTime);
    void DealNewHand(int numCards = 12);
    void ShuffleDeck();
    void Cleanup();
    
    CardDeck& GetDeck() { return deck; }
    CardHand& GetPlayerHand() { return hand; }
    CardHand& GetOpponentHand(int index) { return opponentHands[index]; }

    bool IsDealing() const { return isDealing; }
    Texture2D GetCardBack() const { return deck.cardBackTexture; }

private:
    CardDeck deck;
    CardHand hand;
    CardHand opponentHands[2];

    bool isDealing = false;
    int cardsToDeal = 0;
    int totalCardsDealt = 0;
    int cardsDealt = 0;
    float dealTimer = 0.0f;
    int currentBatch = 0;
    int currentPlayer = 0;
    int cardsDealtToCurrentPlayer = 0;

    //SPEEDING UP FOR TESTING
    static constexpr float CARD_DEAL_DELAY = 0.0f;
    static constexpr float BATCH_DELAY = 0.0f;
    static constexpr float PLAYER_DELAY = 0.0f;
    // static constexpr float CARD_DEAL_DELAY = 0.15f;
    // static constexpr float BATCH_DELAY = 0.5f;
    // static constexpr float PLAYER_DELAY = 0.15f;
    static constexpr int CARDS_PER_BATCH = 4;
    static constexpr int NUM_PLAYERS = 3;

    void DealNextCard();
    Vector2 GetDealStartPosition();
};

