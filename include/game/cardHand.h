#pragma once
#include <vector>
#include "rendering/cardSprite.h"

class CardHand
{
public:
    enum class Position
    {
        BOTTOM,   // Player hand (bottom center)
        TOP_LEFT, // Opponent 1
        TOP_RIGHT // Opponent 2
    };

    void Update(float deltaTime);
    void Draw(bool opp = false) const;
    void AddCard(CardSprite *card);
    void AddCardSafe(CardSprite *card, int index);
    void RemoveCard(int index);
    void Clear();
    void ResetHand();
    void ArrangeCards(int skipIndex = -1);

    int FindInsertPosition(Vector2 draggedCardPos, int draggedCardIndex);
    int FindInsertPosition(Vector2 draggedCardPos);
    void ReorderCard(int fromIndex, int toIndex);

    void SetPosition(Position pos) { position = pos; }
    void SetSelectedCard(int i) { selectedCardIdx = i; }
    CardSprite *GetSelectedCard();
    int GetSelectedCardIndex() { return selectedCardIdx; }

    int GetHandSize() const { return cards.size(); }
    CardSprite *GetCard(int index);
    int GetCardIndex(CardSprite *card);
    static constexpr int MAX_HAND_SIZE = 12;

private:
    std::vector<CardSprite *> cards;
    int selectedCardIdx = -1;

    Position position = Position::BOTTOM;
};






