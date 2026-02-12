#pragma once
#include "raylib.h"

class CardSprite
{
public:
    CardSprite(Texture2D texture, Texture2D backTexture, Vector2 position, float rotation, float scale);

    void Update(float deltaTime);
    void Draw() const;
    void DrawBack() const;

    void SetPosition(Vector2 newPos);
    void SetRotation(float newRot);
    void SetScale(float newScale);
    void SetTargetPosition(Vector2 newTargetPos) { targetPos = newTargetPos; }
    void SetTargetRotation(float newTargetRot) { targetRot = newTargetRot; }
    void SetTargetScale(float newTargetScale) { targetScale = newTargetScale; }
    void SetTexture(Texture2D newTex) { tex = newTex; }
    void SetBackTexture(Texture2D newBackTex) { backTex = newBackTex; }
    void SetPivotPoint(Vector2 newPivot) { pivotPoint = newPivot; }
    void SetLerpSpeed(float newSpeed) { lerpSpeed = newSpeed; }

    Texture2D GetTexture() const { return tex; }
    Vector2 GetPosition() const { return pos; }
    float GetRotation() const { return rot; }
    Vector2 GetSize() const { return Vector2{static_cast<float>(tex.width), static_cast<float>(tex.height)}; }
    Rectangle GetCardSpriteRect() const;
    Vector2 GetPivotPoint() const { return pivotPoint; }

private:
    Texture2D tex;
    Texture2D backTex;

    Vector2 pos;
    float rot;
    float scale;

    Vector2 targetPos;
    float targetRot;
    float targetScale;

    Vector2 pivotPoint;

    float  lerpSpeed = 10.0f;
};