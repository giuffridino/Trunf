#include "rendering/cardSprite.h"
#include "raymath.h"
#include <iostream>

CardSprite::CardSprite(Texture2D texture, Texture2D backTexture, Vector2 position, float rotation, float scale)
{
    tex = texture;
    backTex = backTexture;
    pos = position;
    targetPos = pos;
    rot = rotation;
    targetRot = rotation;
    this->scale = scale;
    targetScale = scale;

    pivotPoint = Vector2{static_cast<float>(tex.width) / 2.0f, static_cast<float>(tex.height) / 2.0f}; //Default at the bottom center
    lerpSpeed = 10.0f;
}

void CardSprite::Update(float deltaTime)
{
    pos = Vector2Lerp(pos, targetPos, lerpSpeed * deltaTime);
    rot = Lerp(rot, targetRot, lerpSpeed * deltaTime);
    scale = Lerp(scale, targetScale, lerpSpeed * deltaTime);
}

void CardSprite::Draw() const
{
    DrawTexturePro(
        tex,
        Rectangle{0, 0, (float)tex.width, (float)tex.height},
        Rectangle{pos.x, pos.y, tex.width * scale, tex.height * scale}, 
        Vector2{pivotPoint.x * scale, pivotPoint.y * scale},
        rot,
        WHITE
    );
}

void CardSprite::DrawBack() const
{
    DrawTexturePro(
        backTex,
        Rectangle{0, 0, (float)backTex.width, (float)backTex.height},
        Rectangle{pos.x, pos.y, backTex.width * scale, backTex.height * scale}, 
        Vector2{pivotPoint.x * scale, pivotPoint.y * scale},
        rot,
        WHITE
    );
}

void CardSprite::SetPosition(Vector2 newPos)
{
    pos = newPos;
    targetPos = newPos;
}

void CardSprite::SetRotation(float newRot)
{
    rot = newRot;
    targetRot = newRot;
}

void CardSprite::SetScale(float newScale)
{
    scale = newScale;
    targetScale = newScale;
}

Rectangle CardSprite::GetCardSpriteRect() const
{
    return Rectangle{
        pos.x,
        pos.y,
        static_cast<float>(tex.width),
        static_cast<float>(tex.height)
    };
}