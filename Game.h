#pragma once
#include "Player.h"
#include "Asteroid.h"
#include "Bullet.h"
#include "Particle.h"
#include "Shield.h"
#include "Heart.h"
class Game {
private:
    static const int ASTEROID_COUNT=4;
    static const int BULLET_COUNT=20;
    static const int STAR_COUNT=80;
    static const int PARTICLE_COUNT=100;
    Player player;
    Asteroid asteroids[ASTEROID_COUNT];
    Bullet bullets[BULLET_COUNT];
    Particle particles[PARTICLE_COUNT];
    Shield shield;
    Heart heart;
    Vector2 stars[STAR_COUNT];
    float starSizes[STAR_COUNT];
    int score,highScore,currentScreen;
    bool exitGame,newRecord;
    float fireTimer,bonusTimer,nextBonusTime;
    void initialize();
    void update();
    void draw();
    void drawBackground();
    void drawMenu();
    void drawSettings();
    void drawPause();
    void drawGameOver();
    void restart();
    void loadHighScore();
    void saveHighScore();
public:
    Game();
    void run();
};