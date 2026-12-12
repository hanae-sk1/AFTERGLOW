#include "Bullet.h"
Bullet::Bullet(float x,float y):GameObject(x,y){speed=650;active=false;}
void Bullet::update(float dt){if(!active)return;position.y-=speed*dt;if(position.y<-20)active=false;}
void Bullet::draw(){
    if(!active)return;
    DrawCircle((int)position.x,(int)position.y,14,Color{240,91,145,45});
    DrawCircle((int)position.x,(int)position.y,9,Color{255,125,180,255});
    DrawCircle((int)position.x,(int)position.y,4,WHITE);
}
void Bullet::activate(float x,float y){position={x,y};active=true;}
void Bullet::deactivate(){active=false;}
bool Bullet::isActive(){return active;}