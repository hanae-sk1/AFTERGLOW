
#pragma once
#include "GameObject.h"
#include "Particle.h"
#include <cmath>

class Asteroid : public GameObject
{
private:
    float speed;

public:
    Asteroid(float x = 0, float y = 0, float s = 1.0f);

    void draw() override;
    void update(float deltaTime) override;

    void reset();
    bool hasPassedBottom();
    void createExplosion(Particle particles[], int count);
};
