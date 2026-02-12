#include "game/game.h"
#include "raymath.h"
#include "input/collision2D.h"
#include "input/inputManager.h"
#include <iostream>

void Game::Start()
{
    dealer.Initialize();
    dealer.GetOpponentHand(0).SetPosition(CardHand::Position::TOP_LEFT);
    dealer.GetOpponentHand(1).SetPosition(CardHand::Position::TOP_RIGHT);
    dealer.DealNewHand(12);
}

void Game::Update(float deltaTime)
{
    dealer.Update(deltaTime);

    auto &hand = dealer.GetPlayerHand();
    hand.Update(deltaTime);
    dealer.GetOpponentHand(0).Update(deltaTime);
    dealer.GetOpponentHand(1).Update(deltaTime);
    
    dragger.Update(deltaTime);
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && hand.GetSelectedCard() != nullptr)
    {
        int selectedIdx = hand.GetSelectedCardIndex();
        dragger.StartDragging(hand.GetSelectedCard(), selectedIdx, &hand);
    }
    else if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON) && dragger.IsDragging())
    {
        dragger.StopDragging();
        // hand.ArrangeCards();
    }


    // HOVERING
    if (!dealer.IsDealing() && hand.GetHandSize() > 0 && !dragger.IsDragging())
    {
        hand.ResetHand();

        for (int i = hand.GetHandSize() - 1; i >= 0; i--)
        {
            CardSprite *card = hand.GetCard(i);
            if (card == nullptr)
                continue;

            Vector2 origin = card->GetPivotPoint();
            if (IsMouseOverRotatedRect(card->GetCardSpriteRect(), card->GetRotation(), origin))
            {
                hand.SetSelectedCard(i);
                card->SetTargetScale(1.5f);
                break;
            }
        }
        hand.ArrangeCards();
    }
    if (dealer.IsDealing())
    {
        dealer.GetOpponentHand(0).ArrangeCards();
        dealer.GetOpponentHand(1).ArrangeCards();
    }

    

    if (IsKeyPressed(KEY_SPACE))
    {
        hand.RemoveCard(0);
    }
    else if (IsKeyPressed(KEY_Q))
    {
        dealer.DealNewHand(12);
    }
}

void Game::Draw()
{
    dealer.GetOpponentHand(0).Draw(true);
    dealer.GetOpponentHand(1).Draw(true);
    dealer.GetPlayerHand().Draw();

    CardSprite *draggedCard = dragger.GetDraggedCard();
    if(draggedCard != nullptr)
    {
        dragger.GetDraggedCard()->Draw();
    }
}

void Game::Cleanup()
{
    dealer.Cleanup();
}