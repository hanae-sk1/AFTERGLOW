
#include "Game.h"
#include <fstream>

// BUTTON POSITIONS
static const Rectangle PLAY = { 400, 285, 200, 55 };
static const Rectangle SETTINGS = { 400, 365, 200, 55 };
static const Rectangle EXIT = { 400, 445, 200, 55 };

static const Rectangle RESUME = { 350, 390, 300, 55 };
static const Rectangle PAUSE_MENU = { 350, 465, 300, 55 };

static const Rectangle AGAIN = { 350, 405, 300, 55 };
static const Rectangle OVER_MENU = { 350, 480, 300, 55 };

static const Rectangle BACK = { 400, 520, 200, 50 };


// DRAW BUTTON
static void button(Rectangle r, const char* label, Color accent)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), r);

    DrawRectangleRounded(r, 0.22f, 10, Color{ 31, 25, 51, 255 });

    DrawRectangleRoundedLinesEx(
        r, 0.22f, 10,
        hover ? 3.0f : 1.5f,
        hover ? accent : Color{ 85, 65, 110, 255 }
    );

    int w = MeasureText(label, 20);

    DrawText(
        label,
        (int)(r.x + (r.width - w) / 2),
        (int)(r.y + 17),
        20,
        hover ? WHITE : Color{ 239, 232, 218, 255 }
    );
}


// CONSTRUCTOR
Game::Game() : player(500, 550)
{
    score = 0;
    highScore = 0;
    currentScreen = 0;
    exitGame = false;
    newRecord = false;

    fireTimer = 0;
    bonusTimer = 0;
    nextBonusTime = 12;

    for (int i = 0; i < STAR_COUNT; i++)
    {
        stars[i] = {
            (float)GetRandomValue(0, 1000),
            (float)GetRandomValue(0, 650)
        };

        starSizes[i] = (float)GetRandomValue(1, 3);
    }
}


// INITIALIZE
void Game::initialize()
{
    InitWindow(1000, 650, "AFTERGLOW");
    SetTargetFPS(60);

    loadHighScore();

    for (int i = 0; i < ASTEROID_COUNT; i++)
    {
        asteroids[i].reset();
    }

    nextBonusTime = (float)GetRandomValue(5, 8);
}


// LOAD BEST SCORE
void Game::loadHighScore()
{
    std::ifstream f("highscore.txt");

    if (f.is_open())
    {
        f >> highScore;
        f.close();
    }
}


// SAVE BEST SCORE
void Game::saveHighScore()
{
    std::ofstream f("highscore.txt");

    if (f.is_open())
    {
        f << highScore;
        f.close();
    }
}


// RESTART GAME
void Game::restart()
{
    score = 0;
    newRecord = false;

    player.reset();

    for (int i = 0; i < ASTEROID_COUNT; i++)
    {
        asteroids[i].reset();
    }

    for (int i = 0; i < BULLET_COUNT; i++)
    {
        bullets[i].deactivate();
    }

    for (int i = 0; i < PARTICLE_COUNT; i++)
    {
        particles[i] = Particle();
    }

    shield.deactivate();
    heart.deactivate();

    fireTimer = 0;
    bonusTimer = 0;

    nextBonusTime = (float)GetRandomValue(10, 18);

    currentScreen = 1;
}


// UPDATE GAME
void Game::update()
{
    // ESC closes the game from every screen.
    if (IsKeyPressed(KEY_ESCAPE))
    {
        exitGame = true;
        return;
    }

    // MAIN MENU
    if (currentScreen == 0)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 m = GetMousePosition();

            if (CheckCollisionPointRec(m, PLAY))
                restart();

            else if (CheckCollisionPointRec(m, SETTINGS))
                currentScreen = 3;

            else if (CheckCollisionPointRec(m, EXIT))
                exitGame = true;
        }

        return;
    }

    // SETTINGS
    if (currentScreen == 3)
    {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), BACK))
        {
            currentScreen = 0;
        }

        return;
    }

    // GAME OVER
    if (currentScreen == 2)
    {
        if (IsKeyPressed(KEY_ENTER))
            restart();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 m = GetMousePosition();

            if (CheckCollisionPointRec(m, AGAIN))
                restart();

            else if (CheckCollisionPointRec(m, OVER_MENU))
                currentScreen = 0;
        }

        return;
    }

    // PAUSE
    if (currentScreen == 4)
    {
        if (IsKeyPressed(KEY_P))
            currentScreen = 1;

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 m = GetMousePosition();

            if (CheckCollisionPointRec(m, RESUME))
                currentScreen = 1;

            else if (CheckCollisionPointRec(m, PAUSE_MENU))
                currentScreen = 0;
        }

        return;
    }

    if (IsKeyPressed(KEY_P))
    {
        currentScreen = 4;
        return;
    }

    float dt = GetFrameTime();

    player.update(dt);


    // CONTINUOUS SHOOTING
    fireTimer -= dt;

    if (IsKeyDown(KEY_SPACE) && fireTimer <= 0)
    {
        player.shoot(bullets, BULLET_COUNT);
        fireTimer = 0.20f;
    }


    // BONUS SPAWNING
    bonusTimer += dt;

    if (bonusTimer >= nextBonusTime)
    {
        bonusTimer = 0;
        nextBonusTime = (float)GetRandomValue(10, 18);

        if (!shield.isActive() && !heart.isActive())
        {
            if (GetRandomValue(1, 4) <= 3)
                shield.reset();
            else
                heart.reset();
        }
    }


    // BONUS MOVEMENT AND COLLECTION
    shield.update(dt);
    heart.update(dt);

    if (shield.isActive() && shield.checkCollisionWithPlayer(player))
    {
        player.activateShield();
        shield.deactivate();
    }

    if (heart.isActive() && heart.checkCollisionWithPlayer(player))
    {
        player.addLife();
        heart.deactivate();
    }


    // UPDATE BULLETS
    for (int i = 0; i < BULLET_COUNT; i++)
    {
        bullets[i].update(dt);
    }


    // UPDATE PARTICLES
    for (int i = 0; i < PARTICLE_COUNT; i++)
    {
        particles[i].update(dt);
    }


    // UPDATE ASTEROIDS
    for (int i = 0; i < ASTEROID_COUNT; i++)
    {
        asteroids[i].update(dt);
    }


    // BULLET / ASTEROID COLLISIONS
    for (int i = 0; i < ASTEROID_COUNT; i++)
    {
        for (int j = 0; j < BULLET_COUNT; j++)
        {
            if (bullets[j].isActive() &&
                asteroids[i].checkCollision(bullets[j], 25, 9))
            {
                // CREATE EXPLOSION PARTICLES
                asteroids[i].createExplosion(particles, PARTICLE_COUNT);

                bullets[j].deactivate();

                score += 10;

                // UPDATE BEST SCORE
                if (score > highScore)
                {
                    highScore = score;
                    newRecord = true;
                    saveHighScore();
                }

                asteroids[i].reset();

                break;
            }
        }


        // ASTEROID / PLAYER COLLISION
        if (asteroids[i].checkCollision(player, 29, 27))
        {
            if (!player.hasShield() && !player.isInvulnerable())
            {
                player.takeHit();
            }

            asteroids[i].reset();
        }


        // ASTEROID PASSES THE BOTTOM
        if (asteroids[i].hasPassedBottom())
        {
            if (!player.hasShield() && !player.isInvulnerable())
            {
                player.takeHit();
            }

            asteroids[i].reset();
        }


        // GAME OVER
        if (!player.isAlive())
        {
            currentScreen = 2;
            break;
        }
    }
}


// BACKGROUND
void Game::drawBackground()
{
    ClearBackground(Color{ 15, 13, 31, 255 });

    // Stars stop moving while paused.
    if (currentScreen != 4)
    {
        float dt = GetFrameTime();

        for (int i = 0; i < STAR_COUNT; i++)
        {
            stars[i].y += (12 + starSizes[i] * 12) * dt;

            if (stars[i].y > 655)
            {
                stars[i].y = -5;
                stars[i].x = (float)GetRandomValue(0, 1000);
            }
        }
    }

    for (int i = 0; i < STAR_COUNT; i++)
    {
        DrawCircle(
            (int)stars[i].x,
            (int)stars[i].y,
            starSizes[i] * 0.6f,
            Color{ 190, 175, 220, 190 }
        );
    }

    DrawCircle(820, 135, 110, Color{ 57, 32, 79, 100 });
    DrawCircleLines(820, 135, 110, Color{ 166, 77, 154, 100 });

    DrawCircle(180, 430, 170, Color{ 50, 25, 70, 45 });
}


// MAIN MENU
void Game::drawMenu()
{
    DrawText("AFTERGLOW", 315, 115, 58, WHITE);

    DrawText(
        "SPACE ARCADE",
        420, 185, 20,
        Color{ 240, 91, 145, 255 }
    );

    button(PLAY, "PLAY", Color{ 240, 91, 145, 255 });
    button(SETTINGS, "SETTINGS", Color{ 88, 205, 230, 255 });
    button(EXIT, "EXIT", Color{ 255, 152, 92, 255 });

    DrawText(
        "ARROWS / WASD : MOVE     SPACE : SHOOT     P : PAUSE",
        205, 570, 15,
        Color{ 239, 232, 218, 255 }
    );
}


// SETTINGS
void Game::drawSettings()
{
    DrawText("SETTINGS & HOW TO PLAY", 280, 105, 35, WHITE);

    DrawText("MOVE", 250, 205, 20, Color{ 88, 205, 230, 255 });
    DrawText("Arrow keys or W A S D", 450, 205, 20, WHITE);

    DrawText("SHOOT", 250, 255, 20, Color{ 240, 91, 145, 255 });
    DrawText("Hold SPACE to fire continuously", 450, 255, 20, WHITE);

    DrawText("PAUSE", 250, 305, 20, Color{ 255, 152, 92, 255 });
    DrawText("Press P to pause / resume", 450, 305, 20, WHITE);

    DrawText("BONUS", 250, 355, 20, Color{ 88, 205, 230, 255 });
    DrawText("Shield = 5 seconds | Heart = +1 life", 450, 355, 20, WHITE);

    DrawText("GOAL", 250, 405, 20, Color{ 240, 91, 145, 255 });
    DrawText("Destroy asteroids (+10 points).", 450, 405, 20, WHITE);

    button(BACK, "BACK", Color{ 88, 205, 230, 255 });
}


// PAUSE SCREEN
void Game::drawPause()
{
    DrawRectangle(0, 0, 1000, 650, Color{ 8, 5, 20, 205 });

    DrawText("PAUSED", 390, 205, 55, WHITE);

    DrawText(
        TextFormat("SCORE: %d", score),
        435, 290, 25,
        Color{ 239, 232, 218, 255 }
    );

    button(RESUME, "RESUME", Color{ 88, 205, 230, 255 });
    button(PAUSE_MENU, "MAIN MENU", Color{ 240, 91, 145, 255 });

    DrawText(
        "P : RESUME     ESC : QUIT",
        385, 555, 17,
        Color{ 177, 164, 199, 255 }
    );
}


// GAME OVER SCREEN
void Game::drawGameOver()
{
    DrawRectangle(0, 0, 1000, 650, Color{ 8, 5, 20, 190 });

    DrawText("GAME OVER", 315, 180, 55, Color{ 240, 91, 145, 255 });

    DrawText(
        TextFormat("FINAL SCORE: %d", score),
        390, 275, 25,
        Color{ 239, 232, 218, 255 }
    );

    DrawText(
        TextFormat("BEST SCORE: %d", highScore),
        405, 315, 20,
        Color{ 88, 205, 230, 255 }
    );

    if (newRecord)
    {
        DrawText(
            "NEW RECORD!",
            410, 350, 25,
            Color{ 255, 152, 92, 255 }
        );
    }

    button(AGAIN, "PLAY AGAIN", Color{ 88, 205, 230, 255 });
    button(OVER_MENU, "MAIN MENU", Color{ 240, 91, 145, 255 });

    DrawText(
        "ENTER : PLAY AGAIN     ESC : QUIT",
        320, 570, 17,
        Color{ 177, 164, 199, 255 }
    );
}


// DRAW GAME
void Game::draw()
{
    BeginDrawing();

    drawBackground();

    if (currentScreen == 0)
    {
        drawMenu();
    }
    else if (currentScreen == 3)
    {
        drawSettings();
    }
    else
    {
        for (int i = 0; i < ASTEROID_COUNT; i++)
            asteroids[i].draw();

        for (int i = 0; i < BULLET_COUNT; i++)
            bullets[i].draw();

        for (int i = 0; i < PARTICLE_COUNT; i++)
            particles[i].draw();

        shield.draw();
        heart.draw();
        player.draw();
     // SCORE PANEL
        DrawRectangleRounded(
            Rectangle{ 18, 15, 260, 76 },
            0.18f, 8,
            Color{ 15, 12, 35, 235 }
        );
        DrawRectangleRoundedLinesEx(
            Rectangle{ 18, 15, 260, 76 },
            0.18f, 8, 1.5f,
            Color{ 150, 90, 210, 220 }
        );
        DrawText(
            TextFormat("%d", score),
            32, 42, 25,
            Color{ 239, 232, 218, 255 }
        );

        DrawText(
            TextFormat("BEST: %d", highScore),
            135, 47, 17,
            Color{ 88, 205, 230, 255 }
        );


        player.drawLives();

        if (currentScreen == 4)
        {
            drawPause();
        }
        else if (currentScreen == 2)
        {
            drawGameOver();
        }
        else
        {
            DrawText(
                "P : PAUSE",
                850, 22, 16,
                Color{ 177, 164, 199, 255 }
            );
        }
    }

    EndDrawing();
}

// RUN GAME
void Game::run()
{
    initialize();

    while (!WindowShouldClose() && !exitGame)
    {
        update();
        draw();
    }

    CloseWindow();
}
