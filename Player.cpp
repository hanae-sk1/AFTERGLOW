#include "Player.h"
Player::Player(float x,float y):GameObject(x,y){
    speed=400;lives=3;shieldActive=false;shieldTimer=0;invulnerabilityTimer=0;
}
void Player::update(float dt){
    if(IsKeyDown(KEY_LEFT)||IsKeyDown(KEY_A))position.x-=speed*dt;
    if(IsKeyDown(KEY_RIGHT)||IsKeyDown(KEY_D))position.x+=speed*dt;
    if(IsKeyDown(KEY_UP)||IsKeyDown(KEY_W))position.y-=speed*dt;
    if(IsKeyDown(KEY_DOWN)||IsKeyDown(KEY_S))position.y+=speed*dt;
    if(position.x<35)position.x=35;if(position.x>965)position.x=965;
    if(position.y<40)position.y=40;if(position.y>610)position.y=610;
    if(shieldActive){shieldTimer-=dt;if(shieldTimer<=0){shieldTimer=0;shieldActive=false;}}
    if(invulnerabilityTimer>0){invulnerabilityTimer-=dt;if(invulnerabilityTimer<0)invulnerabilityTimer=0;}
}
void Player::draw(){
    if(invulnerabilityTimer>0 && ((int)(GetTime()*12)%2==0))return;
    DrawCircle((int)position.x,(int)position.y+3,28,Color{166,77,154,40});
    DrawTriangle({position.x,position.y-28},{position.x+23,position.y+20},{position.x-23,position.y+20},Color{88,205,230,255});
    DrawTriangle({position.x,position.y-15},{position.x+9,position.y+12},{position.x-9,position.y+12},Color{239,232,218,255});
    DrawCircle((int)position.x,(int)position.y+18,5,Color{240,91,145,255});
    if(shieldActive){DrawCircleLines((int)position.x,(int)position.y,35,Color{88,205,230,230});DrawCircleLines((int)position.x,(int)position.y,40,Color{88,205,230,100});}
}
void Player::shoot(Bullet b[],int n){for(int i=0;i<n;i++)if(!b[i].isActive()){b[i].activate(position.x,position.y-27);return;}}
void Player::loseLife(){if(lives>0)lives--;}
void Player::takeHit(){if(invulnerabilityTimer>0||shieldActive)return;loseLife();invulnerabilityTimer=1.5f;}
bool Player::isAlive(){return lives>0;}
int Player::getLives(){return lives;}
void Player::drawLives(){DrawText(TextFormat("LIVES: %d",lives),25,22,20,WHITE);}
void Player::activateShield(){shieldActive=true;shieldTimer=5.0f;}
bool Player::hasShield(){return shieldActive;}
bool Player::isInvulnerable(){return invulnerabilityTimer>0;}
bool Player::checkCollisionWithShield(Vector2 p){return CheckCollisionCircles(position,26,p,20);}
void Player::addLife(){if(lives<5)lives++;}
void Player::reset(){position={500,550};lives=3;shieldActive=false;shieldTimer=0;invulnerabilityTimer=0;}