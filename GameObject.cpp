#include "GameObject.h"

GameObject::GameObject(float x, float y)
{
    position.x = x;
    position.y = y;
}

bool GameObject::checkCollision(GameObject& other, float radius1, float radius2)
{
    return CheckCollisionCircles(position, radius1, other.position, radius2);
}

GameObject::~GameObject()
{
}