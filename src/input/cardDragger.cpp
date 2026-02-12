#include "input/cardDragger.h"
#include "raylib.h"
#include "raymath.h"
#include <iostream>

void CardDragger::Update(float deltaTime)
{
    if (!isDragging)
        return;


    Vector2 mousePos = GetMousePosition();
    if (!cardHasReachedOnce && Vector2Distance(mousePos, card->GetPosition()) < 2.5f)
    {
        card->SetLerpSpeed(10.0f);
        cardHasReachedOnce = true;
    }
    (cardHasReachedOnce) ? card->SetPosition(mousePos) : card->SetTargetPosition(mousePos);
    // card->SetPosition(mousePos);
    // card->SetTargetRotation(0.0f);

    int currentIndex = handRef->GetSelectedCardIndex();
    int newIndex = handRef->FindInsertPosition(card->GetPosition(), currentIndex);
    SetInsertIndex(newIndex);

    if (newIndex != currentIndex)
    {
        cardHasReachedOnce = true;
        handRef->ReorderCard(currentIndex, newIndex);
    }
    // handRef->ArrangeCards(hand.GetSelectedCardIndex());


    float screenH = static_cast<float>(GetScreenHeight());
    if (card->GetPosition().y >= screenH * 0.75f)
    {
        if (!cardHeldInHand)
        {
            int newIndex = handRef->FindInsertPosition(card->GetPosition());
            handRef->AddCardSafe(card, newIndex);
            cardHeldInHand = true;
        }
    }
    else if (cardHeldInHand)
    {
        card->SetTargetRotation(0.0f);
        handRef->RemoveCard(handRef->GetCardIndex(card));
        cardHeldInHand = false;
    }

    card->Update(deltaTime);
    // if (!cardHeldInHand)
    // {
    //     card->Update(deltaTime);
    // }

    handRef->ArrangeCards(100);
    // handRef->ArrangeCards(handRef->GetSelectedCardIndex());
}

void CardDragger::StartDragging(CardSprite *card, int originalIndex, CardHand *hand)
{
    isDragging = true;
    this->card = card;
    this->originalIndex = originalIndex;
    this->insertIndex = originalIndex;
    card->SetTargetScale(1.1f);
    cardHasReachedOnce = false;
    card->SetLerpSpeed(20.0f);
    cardHeldInHand = true;
    handRef = hand;
}

void CardDragger::StopDragging()
{
    if (!cardHeldInHand)
    {
        int newIndex = handRef->FindInsertPosition(card->GetPosition(), handRef->GetSelectedCardIndex());
        handRef->AddCardSafe(card, newIndex);
    }

    card->SetLerpSpeed(10.0f);
    isDragging = false;
    card = nullptr;
    originalIndex = -1;
    insertIndex = -1;
}