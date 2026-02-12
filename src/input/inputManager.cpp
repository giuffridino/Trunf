// #include "input/inputManager.h"
// #include "raylib.h"
// #include "input/collision2D.h"

// InputManager* InputManager::instancePtr = nullptr;

// void InputManager::Update(float deltaTime, CardHand& hand, CardDealer& dealer)
// {
//     if (!dealer.IsDealing())
//     {
//         hand.ResetHand();

//         for (int i = hand.GetHandSize() - 1; i >= 0; i--)
//         {
//             CardSprite* card = hand.GetCard(i);
//             if (card == nullptr) continue;
    
//             if(IsMouseOverRotatedRect(card->GetCardSpriteRect(), card->GetRotation(), {116 / 2.0f, 154}))
//             {
//                 hand.selectedCard = i;
//                 card->SetTargetScale(1.5f);
//                 break;
//             }
//         }
//         hand.ArrangeCards(true);
//     }

//     if (IsKeyPressed(KEY_SPACE)) 
//     {
//         hand.RemoveCard(0);
//     }
//     else if (IsKeyPressed(KEY_Q))
//     {
//         dealer.DealNewHand(12);
//     }
// }

