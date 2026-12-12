#pragma once
#include "GameObject.h"

class Particle : public GameObject
{
private:
    Vector2 velocity;
    float life;
    Color color;
    bool active;

public:
    Particle();

    void update(float deltaTime) override;
    void draw() override;
    bool isActive();

    void activate(float x, float y, float vx, float vy, Color c);
};
