#pragma once
#include "raylib.h"

// bool IsMouseOverSpriteAlpha(
//     Texture2D tex,
//     Vector2 pos,
//     float scale,
//     Image image,
//     Color* pixels,
//     unsigned char alphaThreshold)


Rectangle GetSpriteRect(Texture2D tex, Vector2 pos);

bool IsMouseOverSpriteRect(Rectangle spriteRect);

bool IsMouseOverRotatedRect(Rectangle rect, float rot);
bool IsMouseOverRotatedRect(Rectangle rect, float rot, Vector2 origin);

float CalculateTriangleArea(Vector2 A, Vector2 B, Vector2 C);