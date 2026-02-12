#include "game/cardDealer.h"
#include <iostream>

void CardDealer::Initialize()
{
    deck.Setup();
    deck.Shuffle();
}

void CardDealer::DealNewHand(int numCards)
{
    deck.Shuffle(); //Shuffle and replenish deck
    hand.Clear();
    opponentHands[0].Clear();
    opponentHands[1].Clear();
    
    numCards = std::min(numCards, CardHand::MAX_HAND_SIZE);
    numCards = std::min(numCards, deck.GetRemainingCards());
    
    cardsToDeal = numCards;
    totalCardsDealt = 0;
    currentBatch = 0;
    currentPlayer = 0;
    cardsDealtToCurrentPlayer = 0;
    dealTimer = 0.0f;
    isDealing = true;
}

Vector2 CardDealer::GetDealStartPosition()
{
    // All cards start from center-top (like dealer position)
    return Vector2{GetScreenWidth() / 2.0f, 50};
}

void CardDealer::Update(float deltaTime)
{
    if (!isDealing) return;

    dealTimer += deltaTime;

    if (totalCardsDealt > 0 && totalCardsDealt % (CARDS_PER_BATCH * NUM_PLAYERS) == 0) {
        if (dealTimer >= BATCH_DELAY) {
            dealTimer = 0.0f;
            currentBatch++;
            currentPlayer = (currentPlayer + 1) % NUM_PLAYERS;
            DealNextCard();
        }
    }
    else if (cardsDealtToCurrentPlayer > 0 && cardsDealtToCurrentPlayer % CARDS_PER_BATCH == 0) {
        if (dealTimer >= PLAYER_DELAY) {
            dealTimer = 0.0f;
            currentPlayer = (currentPlayer + 1) % NUM_PLAYERS;
            cardsDealtToCurrentPlayer = 0;
            DealNextCard();
        }
    }
    else if (dealTimer >= CARD_DEAL_DELAY) {
        dealTimer = 0.0f;
        DealNextCard();
    }
}

void CardDealer::DealNextCard()
{
    if (totalCardsDealt >= cardsToDeal * NUM_PLAYERS) {
        isDealing = false;
        hand.ArrangeCards();
        // opponentHands[0].ArrangeCards();
        // opponentHands[1].ArrangeCards();
        return;
    }

    CardSprite* card = deck.DrawCard();
    if (card == nullptr) {
        isDealing = false;
        return;
    }

    Vector2 startPos = GetDealStartPosition();
    card->SetPosition(startPos);
    card->SetRotation(0.0f);

    if (currentPlayer == 0) {
        card->SetTargetScale(1.0f);
        hand.AddCard(card);
        hand.ArrangeCards();
    }
    else {
        int oppIndex = currentPlayer - 1;  // 0 or 1
        
        // card->SetTexture(GetCardBack());
        card->SetTargetScale(0.4f);
        
        opponentHands[oppIndex].AddCard(card);
    }

    totalCardsDealt++;
    cardsDealtToCurrentPlayer++;
}

void CardDealer::ShuffleDeck()
{
    deck.Shuffle();
}

void CardDealer::Cleanup()
{
    hand.Clear();
    opponentHands[0].Clear();
    opponentHands[1].Clear();
    deck.Cleanup();
}