#pragma once
#include "GameObject.h"
class Bullet : public GameObject {
private:
    float speed;
    bool active;
public:
    Bullet(float x=0, float y=0);
    void update(float deltaTime) override;
    void draw() override;
    void activate(float x, float y);
    void deactivate();
    bool isActive();
};