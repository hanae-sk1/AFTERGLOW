
#pragma once
#include "GameObject.h"

class Player;

class Shield : public GameObject
{
private:
    float speed;
    bool active;

public:
    Shield();

    void update(float deltaTime) override;
    void draw() override;

    void reset();
    void deactivate();
    bool isActive();

    bool checkCollisionWithPlayer(Player& player);
};
