
#include "Asteroid.h"
#include <cmath>

Asteroid::Asteroid(float x, float y, float s)
    : GameObject(x, y)
{
    speed = (float)GetRandomValue(55, 85);
}

void Asteroid::draw()
{
    float t = (float)GetTime();

    // Flame animation
    float flame = 28 + sin(t * 12 + position.x) * 7;

    DrawTriangle(
        Vector2{ position.x - 12, position.y - 8 },
        Vector2{ position.x + 12, position.y - 8 },
        Vector2{ position.x, position.y - flame },
        Color{ 255, 90, 100, 220 }
    );

    DrawTriangle(
        Vector2{ position.x - 7, position.y - 8 },
        Vector2{ position.x + 7, position.y - 8 },
        Vector2{ position.x, position.y - flame + 9 },
        Color{ 255, 160, 80, 255 }
    );

    DrawTriangle(
        Vector2{ position.x - 3, position.y - 8 },
        Vector2{ position.x + 3, position.y - 8 },
        Vector2{ position.x, position.y - flame + 18 },
        Color{ 255, 230, 150, 255 }
    );

    // Asteroid glow
    DrawCircle(
        (int)position.x,
        (int)position.y,
        23,
        Color{ 180, 65, 110, 35 }
    );

    // Main asteroid
    Vector2 p[8] =
    {
        { position.x - 12, position.y - 13 },
        { position.x + 2, position.y - 20 },
        { position.x + 16, position.y - 10 },
        { position.x + 19, position.y + 5 },
        { position.x + 8, position.y + 18 },
        { position.x - 8, position.y + 16 },
        { position.x - 19, position.y + 5 },
        { position.x - 18, position.y - 6 }
    };

    for (int i = 1; i < 7; i++)
    {
        DrawTriangle(
            p[0], p[i], p[i + 1],
            Color{ 105, 65, 100, 255 }
        );
    }

    for (int i = 0; i < 8; i++)
    {
        DrawLineEx(
            p[i],
            p[(i + 1) % 8],
            2,
            Color{ 220, 125, 160, 255 }
        );
    }

    // Glowing cracks
    DrawLineEx(
        Vector2{ position.x - 5, position.y - 8 },
        Vector2{ position.x + 5, position.y + 3 },
        2,
        Color{ 255, 145, 170, 220 }
    );

    DrawLineEx(
        Vector2{ position.x + 5, position.y + 3 },
        Vector2{ position.x + 1, position.y + 12 },
        2,
        Color{ 255, 145, 170, 220 }
    );

    // Craters
    DrawCircle(
        (int)position.x - 6,
        (int)position.y - 3,
        4,
        Color{ 55, 40, 75, 255 }
    );

    DrawCircle(
        (int)position.x + 8,
        (int)position.y + 7,
        3,
        Color{ 55, 40, 75, 255 }
    );
}

void Asteroid::update(float deltaTime)
{
    position.y += speed * deltaTime;
}

void Asteroid::reset()
{
    position.x = GetRandomValue(30, 970);
    position.y = GetRandomValue(-400, -50);
    speed = GetRandomValue(90, 140);
}

bool Asteroid::hasPassedBottom()
{
    return position.y > 670;
}


void Asteroid::createExplosion(Particle particles[], int count)
{
    int created = 0;

    for (int i = 0; i < count && created < 15; i++)
    {
        if (!particles[i].isActive())
        {
            float angle = (float)GetRandomValue(0, 359);
            float speed = (float)GetRandomValue(70, 220);

            float vx = cos(angle * DEG2RAD) * speed;
            float vy = sin(angle * DEG2RAD) * speed;

            int choice = GetRandomValue(0, 2);
            Color c;

            if (choice == 0)
                c = Color{ 255, 100, 140, 255 };
            else if (choice == 1)
                c = Color{ 255, 170, 90, 255 };
            else
                c = Color{ 175, 100, 255, 255 };

            particles[i].activate(position.x, position.y, vx, vy, c);
            created++;
        }
    }
}

