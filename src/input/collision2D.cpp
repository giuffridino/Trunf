#include "input/collision2D.h"
#include "raymath.h"
#include <iostream>

Rectangle GetSpriteRect(Texture2D tex, Vector2 pos)
{
    return Rectangle{
        pos.x,
        pos.y,
        static_cast<float>(tex.width),
        static_cast<float>(tex.height)};
}

bool IsMouseOverSpriteRect(Rectangle spriteRect)
{
    Vector2 mousePos = GetMousePosition();

    return CheckCollisionPointRec(mousePos, spriteRect);
}

float TriangleArea(Vector2 A, Vector2 B, Vector2 C)
{
    float s = (A.x * (B.y - C.y) + B.x * (C.y - A.y) + C.x * (A.y - B.y)) / 2.0f;
    return fabs(s);
}

bool IsMouseOverRotatedRect(Rectangle rect, float rot)
{
    float sinRot = sinf(rot * DEG2RAD);
    float cosRot = cosf(rot * DEG2RAD);

    Vector2 A = Vector2{rect.x,
                        rect.y};
    Vector2 B = Vector2{rect.x + rect.width * cosRot,
                        rect.y + rect.width * sinRot};
    Vector2 C = Vector2{rect.x - rect.height * sinRot,
                        rect.y + rect.height * cosRot};
    Vector2 D = Vector2{rect.x + rect.width * cosRot - rect.height * sinRot,
                        rect.y + rect.width * sinRot + rect.height * cosRot};

    Vector2 P = GetMousePosition();

    float areaSum = TriangleArea(A, P, D) + TriangleArea(D, P, C) + TriangleArea(C, P, B) + TriangleArea(P, B, A);
    float rectArea = rect.width * rect.height;

    return (areaSum <= rectArea);
}

bool IsMouseOverRotatedRect(Rectangle rect, float rot, Vector2 origin)
{
    float sinRot = sinf(rot * DEG2RAD);
    float cosRot = cosf(rot * DEG2RAD);
    float dx = -origin.x;
    float dy = -origin.y;

    Vector2 A = Vector2{rect.x + dx*cosRot - dy*sinRot,
                        rect.y + dx*sinRot + dy*cosRot};
    Vector2 B = Vector2{rect.x + (dx + rect.width)*cosRot - dy*sinRot,
                        rect.y + (dx + rect.width)*sinRot + dy*cosRot};
    Vector2 C = Vector2{rect.x + dx*cosRot - (dy + rect.height)*sinRot,
                        rect.y + dx*sinRot + (dy + rect.height)*cosRot};
    Vector2 D = Vector2{rect.x + (dx + rect.width)*cosRot - (dy + rect.height)*sinRot,
                        rect.y + (dx + rect.width)*sinRot + (dy + rect.height)*cosRot};

    Vector2 P = GetMousePosition();

    float areaSum = TriangleArea(A, P, D) + TriangleArea(D, P, C) + TriangleArea(C, P, B) + TriangleArea(P, B, A);
    float rectArea = rect.width * rect.height;

    return (areaSum <= rectArea);
}