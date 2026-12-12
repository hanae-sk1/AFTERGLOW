#pragma once
#include "GameObject.h"
class Player;
class Heart : public GameObject {
private:
    float speed;
    bool active;
public:
    Heart();
    void update(float deltaTime) override;
    void draw() override;
    void reset();
    void deactivate();
    bool isActive();
    bool checkCollisionWithPlayer(Player& player);
};