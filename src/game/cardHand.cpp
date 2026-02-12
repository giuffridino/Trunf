#include "game/cardHand.h"
#include "raymath.h"
#include <iostream>
#include <cfloat>
#include <algorithm>

void CardHand::Update(float deltaTime)
{
    // if (position == Position::BOTTOM)
    // {
    //     printf("num cards in hand: %i\n", cards.size());
    // }
    
    for (auto *card : cards)
    {
        if (card != nullptr)
        {
            card->Update(deltaTime);
        }
    }
}

void CardHand::AddCard(CardSprite *card)
{
    if (cards.size() < MAX_HAND_SIZE)
    {
        cards.push_back(card);
    }
}

void CardHand::AddCardSafe(CardSprite *card, int index)
{
    if (std::find(cards.begin(), cards.end(), card) == cards.end() && cards.size() < MAX_HAND_SIZE)
    {
        selectedCardIdx = index;
        cards.insert(cards.begin() + index, card);
    }
}

void CardHand::RemoveCard(int index)
{
    if (cards.empty())
        return;
    if (index >= 0 && index < cards.size())
    {
        if (selectedCardIdx != -1)
        {
            cards[selectedCardIdx]->SetTargetScale(1.0f);
            selectedCardIdx = -1;
        }
        cards.erase(cards.begin() + index);
    }
}

void CardHand::Clear()
{
    cards.clear();
}

void CardHand::ResetHand()
{
    if (selectedCardIdx >= 0 && selectedCardIdx < 12)
    {
        GetCard(selectedCardIdx)->SetTargetScale(1.0f);
    }

    selectedCardIdx = -1;
}

void CardHand::ArrangeCards(int skipIndex)
{
    if (cards.empty())
        return;

    int numCards = cards.size();
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());

    // Computing the Bezier curves
    Vector2 p0, p1, p2;       // Bezier control points
    float curveWidth = 0.20f; // Horizontal/Vertical spread
    float arcBulge = 100.0f;  // Pixel height of the curve

    if (position == Position::BOTTOM)
    {
        p0 = {screenW * 0.2f, screenH * 0.9f};
        p1 = {screenW * 0.5f, screenH * 0.75f};
        p2 = {screenW * 0.8f, screenH * 0.9f};
    }
    else
    {
        if (position == Position::TOP_LEFT)
        {
            p0 = {screenW * 0.04f, screenH * curveWidth};
            p2 = {screenW * curveWidth, screenH * 0.04f};
        }
        else
        {
            p0 = {screenW * 0.96f, screenH * curveWidth};
            p2 = {screenW * (1.0f - curveWidth), screenH * 0.04f};
        }
        Vector2 mid = {(p0.x + p2.x) / 2.0f, (p0.y + p2.y) / 2.0f};
        Vector2 dir = {p2.x - p0.x, p2.y - p0.y};
        float length = sqrtf(dir.x * dir.x + dir.y * dir.y);
        Vector2 unitDir = {dir.x / length, dir.y / length};
        Vector2 perpendicular = (position == Position::TOP_LEFT) ? Vector2{-unitDir.y, unitDir.x} : Vector2{unitDir.x, -unitDir.y};
        p1 = {mid.x + perpendicular.x * arcBulge, mid.y + perpendicular.y * arcBulge};
    }

    // Placing the cards on the bezier curves
    float maxPushT = (position == Position::BOTTOM) ? 0.08f : 0.0f;
    const float falloffBase = 0.5f;

    float cardSpacing = 1.0f / MAX_HAND_SIZE;

    float firstCardPosition = 0.5f - (numCards - 1) * cardSpacing / 2.0f;
    // printf("firstCardPosition: %f with skippedIndex: %i\n", firstCardPosition, skipIndex);

    maxPushT = (skipIndex == 100) ? 0.00f : 0.05f;
    if (skipIndex != -1)
    {
        firstCardPosition = 0.5f - (numCards - 2) * cardSpacing / 2.0f;
    }

    // cardSpacing = (skipIndex == -1) ? cardSpacing : 0.0f; //Makes a weird collapsing effect of all the card unto the first one
    for (int i = 0; i < numCards; i++)
    {
        if (i == skipIndex)
            continue;

        float t = firstCardPosition + i * cardSpacing;
        if (skipIndex != -1 && i > skipIndex)
        {
            t = firstCardPosition + (i - 1) * cardSpacing;
        }

        if (position == Position::BOTTOM && selectedCardIdx != -1 && i != selectedCardIdx)
        {
            float dist = static_cast<float>(abs(i - selectedCardIdx));
            float weight = powf(falloffBase, dist - 1);
            float push = maxPushT * weight;

            if (i < selectedCardIdx)
                t -= push;
            else if (i > selectedCardIdx)
                t += push;
        }

        Vector2 pos = GetSplinePointBezierQuad(p0, p1, p2, t);

        Vector2 tangent = {
            2 * (1 - t) * (p1.x - p0.x) + 2 * t * (p2.x - p1.x),
            2 * (1 - t) * (p1.y - p0.y) + 2 * t * (p2.y - p1.y)};
        float rot = atan2f(tangent.y, tangent.x) * RAD2DEG;

        cards[i]->SetTargetPosition(pos);
        cards[i]->SetTargetRotation(rot);
    }
}

int CardHand::FindInsertPosition(Vector2 draggedCardPos, int draggedCardIndex)
{
    if (cards.empty())
        return 0;

    float minDist = FLT_MAX;
    int closestIndex = draggedCardIndex;

    for (int i = 0; i < cards.size(); i++)
    {
        if (i == draggedCardIndex)
            continue;

        float dist = Vector2Distance(draggedCardPos, cards[i]->GetPosition());

        if (dist < minDist)
        {
            minDist = dist;
            closestIndex = i;
        }
    }

    if (closestIndex == draggedCardIndex)
    {
        return draggedCardIndex;
    }

    Vector2 closestPos = cards[closestIndex]->GetPosition();

    if (draggedCardPos.x < closestPos.x)
    {
        return closestIndex;
    }
    else
    {
        return closestIndex + 1;
    }

    return -1;
}

int CardHand::FindInsertPosition(Vector2 draggedCardPos)
{
    if (cards.empty())
        return 0;

    float minDist = FLT_MAX;
    int closestIndex = -1;
    for (int i = 0; i < cards.size(); i++)
    {

        float dist = Vector2Distance(draggedCardPos, cards[i]->GetPosition());

        if (dist < minDist)
        {
            minDist = dist;
            closestIndex = i;
        }
    }

    Vector2 closestPos = cards[closestIndex]->GetPosition();

    if (draggedCardPos.x < closestPos.x)
    {
        return closestIndex;
    }
    else
    {
        return closestIndex + 1;
    }

    return -1;
}

void CardHand::ReorderCard(int fromIndex, int toIndex)
{
    if (fromIndex == toIndex)
        return;
    if (fromIndex < 0 || fromIndex >= cards.size())
        return;
    if (toIndex < 0 || toIndex > cards.size())
        return;

    CardSprite *card = cards[fromIndex];
    cards.erase(cards.begin() + fromIndex);

    if (toIndex > fromIndex)
    {
        toIndex--;
    }

    cards.insert(cards.begin() + toIndex, card);

    selectedCardIdx = toIndex;
}

void CardHand::Draw(bool opp) const
{
    for (int i = 0; i < cards.size(); i++)
    {
        if (i == selectedCardIdx)
            continue;
        (opp) ? cards[i]->DrawBack() : cards[i]->Draw();
    }
    if (selectedCardIdx >= 0 && selectedCardIdx < cards.size())
    {
        (opp) ? cards[selectedCardIdx]->DrawBack() : cards[selectedCardIdx]->Draw();
    }
}

CardSprite *CardHand::GetCard(int index)
{
    if (index >= 0 && index < cards.size())
    {
        return cards[index];
    }
    return nullptr;
}

CardSprite *CardHand::GetSelectedCard()
{
    if (selectedCardIdx == -1)
        return nullptr;

    return cards[selectedCardIdx];
}

int CardHand::GetCardIndex(CardSprite *card)
{
    for(int i = 0; i < cards.size(); i++)
    {
        if (cards[i] == card)
        {
           return i;
        }
    }
    return -1;
}