
#include "Particle.h"

Particle::Particle()
    : GameObject(0, 0)
{
    velocity = { 0, 0 };
    life = 0;
    color = WHITE;
    active = false;
}

void Particle::activate(float x, float y, float vx, float vy, Color c)
{
    position.x = x;
    position.y = y;

    velocity.x = vx;
    velocity.y = vy;

    color = c;
    life = 1.0f;
    active = true;
}

void Particle::update(float deltaTime)
{
    if (!active)
        return;

    position.x += velocity.x * deltaTime;
    position.y += velocity.y * deltaTime;

    life -= deltaTime * 1.5f;

    if (life <= 0)
        active = false;
}

void Particle::draw()
{
    if (!active)
        return;

    Color currentColor = color;
    currentColor.a = (unsigned char)(life * 255);

    float radius = 2 + life * 3;

    DrawCircle(
        (int)position.x,
        (int)position.y,
        radius,
        currentColor
    );
}
bool Particle::isActive()
{
    return active;
}