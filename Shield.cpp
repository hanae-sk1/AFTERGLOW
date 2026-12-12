
#include "Shield.h"
#include "Player.h"

Shield::Shield() : GameObject(0, -100)
{
    speed = 150;
    active = false;
}

void Shield::update(float deltaTime)
{
    if (!active)
        return;

    position.y += speed * deltaTime;

    if (position.y > 680)
        deactivate();
}

void Shield::draw()
{
    if (!active)
        return;

    DrawCircle(
        (int)position.x,
        (int)position.y,
        17,
        Color{ 50, 180, 230, 65 }
    );

    DrawCircleLines(
        (int)position.x,
        (int)position.y,
        17,
        Color{ 100, 220, 255, 255 }
    );

    DrawText(
        "S",
        (int)position.x - 6,
        (int)position.y - 10,
        20,
        WHITE
    );
}

void Shield::reset()
{
    position.x = (float)GetRandomValue(40, 960);
    position.y = -30;
    active = true;
}

void Shield::deactivate()
{
    active = false;
}

bool Shield::isActive()
{
    return active;
}

bool Shield::checkCollisionWithPlayer(Player& player)
{
    if (!active)
        return false;

    return player.checkCollisionWithShield(position);
}