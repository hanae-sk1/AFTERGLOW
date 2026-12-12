#pragma once
#include "GameObject.h"
#include "Bullet.h"
class Player : public GameObject {
private:
    float speed;
    int lives;
    bool shieldActive;
    float shieldTimer;
    float invulnerabilityTimer;
public:
    Player(float x,float y);
    void update(float deltaTime) override;
    void draw() override;
    void shoot(Bullet bullets[],int count);
    void loseLife();
    void takeHit();
    bool isAlive();
    int getLives();
    void drawLives();
    void activateShield();
    bool hasShield();
    bool isInvulnerable();
    bool checkCollisionWithShield(Vector2 p);
    void addLife();
    void reset();
};