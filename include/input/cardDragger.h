#pragma once
#include "rendering/cardSprite.h"
#include "game/cardHand.h"

class CardDragger
{
public:
    void Update(float deltaTime);
    void StartDragging(CardSprite *card, int originalIndex, CardHand* hand);
    void StopDragging();

    void SetDragging(bool flag) { isDragging = flag; }
    bool IsDragging() { return isDragging; }
    CardSprite* GetDraggedCard() const { return card; }
    int GetInsertIndex() const { return insertIndex; }
    void SetInsertIndex(int index) { insertIndex = index; }

private:
    bool isDragging = false;
    CardSprite* card = nullptr;
    int originalIndex = -1;
    int insertIndex = -1;
    CardHand* handRef = nullptr;

    bool cardHasReachedOnce = false;
    bool cardHeldInHand = false;
};