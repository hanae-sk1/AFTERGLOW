#include "Heart.h"
#include "Player.h"
Heart::Heart() :GameObject(0, -100) { speed = 135;active = false; }
void Heart::update(float dt) { if (!active)return;position.y += speed * dt;if (position.y > 680)active = false; }
void Heart::draw() { if (!active)return;DrawCircle((int)position.x, (int)position.y, 22, Color{ 240,91,145,55 });DrawText("+1", (int)position.x - 12, (int)position.y - 10, 20, WHITE); }
void Heart::reset() { position.x = (float)GetRandomValue(40, 960);position.y = -30;active = true; }
void Heart::deactivate() { active = false; }
bool Heart::isActive() { return active; }
bool Heart::checkCollisionWithPlayer(Player& p) { return active && p.checkCollisionWithShield(position); }