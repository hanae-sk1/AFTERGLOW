#pragma once
#include "raylib.h"

class GameObject
{
protected: //les classes filles doivent pouvoir accéder directement à position
    Vector2 position;
    // Vector2 permet de représenter une position avec deux coordonnées.

public:
    
    GameObject(float x, float y);



    // Chaque objet aura son propre comportement.
    virtual void update(float deltaTime) = 0;
    virtual void draw() = 0;

	bool checkCollision(GameObject& other, float radius1, float radius2);
    //raylib fournit une fonction pour vérifier la collision entre deux cercles, on l'utilise ici pour vérifier la collision entre deux GameObject.
    // Destructeur virtuel.
    virtual ~GameObject();
};