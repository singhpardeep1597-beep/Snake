#include "Snake.h"

void Snake::Main()
{
    InitWindow(screenWidth, screenHeight, "Snake Game");
    ChangeDirectory(GetApplicationDirectory());
    InitAudioDevice();

    const char* eatPath =
        "assets/EatSound_CC0_by_EugeneLoza.ogg";

    const char* deathPath =
        "assets/faahhh.mp3";

    const char* musicPath =
        "assets/Swinging Sweet.ogg";

    if (IsAudioDeviceReady())
    {
        if (FileExists(eatPath))
        {
            eatSound = LoadSound(eatPath);
            eatSoundLoaded = IsSoundValid(eatSound);

            if (eatSoundLoaded)
                SetSoundVolume(eatSound, 0.8f);
        }

        if (FileExists(deathPath))
        {
            gameOverSound = LoadSound(deathPath);
            gameOverSoundLoaded = IsSoundValid(gameOverSound);

            if (gameOverSoundLoaded)
                SetSoundVolume(gameOverSound, 1.0f);
        }

        if (FileExists(musicPath))
        {
            backgroundMusic = LoadMusicStream(musicPath);
            musicLoaded = IsMusicValid(backgroundMusic);

            if (musicLoaded)
            {
                backgroundMusic.looping = true;
                SetMusicVolume(backgroundMusic, 0.25f);
            }
        }
    }

    SetTargetFPS(60);
    Start();

    if (musicLoaded)
        PlayMusicStream(backgroundMusic);

    while (!WindowShouldClose())
    {
        if (musicLoaded)
            UpdateMusicStream(backgroundMusic);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        Update();

        EndDrawing();
    }

    if (musicLoaded)
        UnloadMusicStream(backgroundMusic);

    if (eatSoundLoaded)
        UnloadSound(eatSound);

    if (gameOverSoundLoaded)
        UnloadSound(gameOverSound);

    if (IsAudioDeviceReady())
        CloseAudioDevice();
    CloseWindow();
}

void Snake::Start()
{
    grid.clear();
    player.clear();

    speed = Vector2{ 0, 0 };
    nextSpeed = Vector2{ 0, 0 };

    framecount = 0;
    score = 0;

    paused = false;
    gameOver = false;
    won = false;

    for (int i = 0; i <= screenWidth / TileSize; i++)
    {
        float x = min.x + TileSize * i;

        Vector2 s = Vector2{ x, min.y };
        Vector2 e = Vector2{ x, max.y };

        grid.push_back(Line(s, e));
    }

    for (int i = 0; i <= screenHeight / TileSize; i++)
    {
        float y = min.y + TileSize * i;

        Vector2 s = Vector2{ min.x, y };
        Vector2 e = Vector2{ max.x, y };

        grid.push_back(Line(s, e));
    }

    Peice head;
    head.color = DARKBLUE;
    head.position = indexToScreen(true);

    player.push_back(head);

    fruit.color = YELLOW;
    SpawnFruit();
}

void Snake::EndGame(bool victory)
{
    if (gameOver)
        return;

    gameOver = true;
    won = victory;

    if (musicLoaded)
        StopMusicStream(backgroundMusic);

    if (!victory && gameOverSoundLoaded)
        PlaySound(gameOverSound);
}

void Snake::SpawnFruit()
{
    int totalCells =
        (screenWidth / TileSize) *
        (screenHeight / TileSize);

    if ((int)player.size() >= totalCells)
    {
        fruit.position = Vector2{ -TileSize, -TileSize };
        EndGame(true);
        return;
    }

    Vector2 fruitpos;
    bool occupied;

    do
    {
        fruitpos = indexToScreen(true);
        occupied = false;

        for (Peice p : player)
        {
            if (p.position.x == fruitpos.x &&
                p.position.y == fruitpos.y)
            {
                occupied = true;
                break;
            }
        }

    } while (occupied);

    fruit.position = fruitpos;
}

void Snake::Update()
{
    if (gameOver)
    {
        if (IsKeyPressed(KEY_R))
        {
            if (gameOverSoundLoaded)
                StopSound(gameOverSound);

            if (eatSoundLoaded)
                StopSound(eatSound);

            Start();

            if (musicLoaded)
                PlayMusicStream(backgroundMusic);
        }
    }
    else if (IsKeyPressed(KEY_SPACE))
    {
        paused = !paused;

        if (musicLoaded)
        {
            if (paused)
                PauseMusicStream(backgroundMusic);
            else
                ResumeMusicStream(backgroundMusic);
        }
    }

    if (!paused && !gameOver)
    {
        if (IsKeyPressed(KEY_DOWN) && speed.y == 0)
        {
            nextSpeed = Vector2{ 0, TileSize };
        }
        else if (IsKeyPressed(KEY_UP) && speed.y == 0)
        {
            nextSpeed = Vector2{ 0, -TileSize };
        }
        else if (IsKeyPressed(KEY_LEFT) && speed.x == 0)
        {
            nextSpeed = Vector2{ -TileSize, 0 };
        }
        else if (IsKeyPressed(KEY_RIGHT) && speed.x == 0)
        {
            nextSpeed = Vector2{ TileSize, 0 };
        }

        framecount++;

        if (framecount >= 20)
        {
            framecount = 0;
            speed = nextSpeed;

            if (speed.x != 0 || speed.y != 0)
            {
                Vector2 oldTail = player.back().position;

                for (int i = (int)player.size() - 1; i > 0; i--)
                {
                    player[i].position = player[i - 1].position;
                }

                player[0].position.x += speed.x;
                player[0].position.y += speed.y;

                float lastX = max.x - TileSize;
                float lastY = max.y - TileSize;

                if (player[0].position.x > lastX)
                    player[0].position.x = min.x;

                if (player[0].position.x < min.x)
                    player[0].position.x = lastX;

                if (player[0].position.y > lastY)
                    player[0].position.y = min.y;

                if (player[0].position.y < min.y)
                    player[0].position.y = lastY;

                for (int i = 1; i < (int)player.size(); i++)
                {
                    if (player[0].position.x == player[i].position.x &&
                        player[0].position.y == player[i].position.y)
                    {
                        EndGame();
                        break;
                    }
                }

                if (!gameOver &&
                    player[0].position.x == fruit.position.x &&
                    player[0].position.y == fruit.position.y)
                {
                    if (eatSoundLoaded)
                        PlaySound(eatSound);

                    Peice tail;
                    tail.color = BLUE;
                    tail.position = oldTail;

                    player.push_back(tail);
                    score++;

                    SpawnFruit();
                }
            }
        }
    }

    for (Line l : grid)
        l.Draw();

    if (!won)
        fruit.Draw();

    for (Peice p : player)
        p.Draw();

    Rectangle border = Rectangle{
        min.x,
        min.y,
        max.x - min.x,
        max.y - min.y
    };

    DrawRectangleLinesEx(border, 4, BLACK);

    if (gameOver)
    {
        DrawRectangle(
            0, 0,
            screenWidth, screenHeight,
            Fade(BLACK, 0.8f)
        );

        const char* title = won ? "YOU WIN!" : "GAME OVER";
        int titleSize = 80;

        DrawText(
            title,
            (screenWidth - MeasureText(title, titleSize)) / 2,
            175,
            titleSize,
            won ? GREEN : RED
        );

        const char* scoreText =
            TextFormat("Final Score: %d", score);

        DrawText(
            scoreText,
            (screenWidth - MeasureText(scoreText, 35)) / 2,
            290,
            35,
            WHITE
        );

        const char* restartText = "Press R to Restart";

        DrawText(
            restartText,
            (screenWidth - MeasureText(restartText, 25)) / 2,
            375,
            25,
            YELLOW
        );

        const char* exitText = "Press ESC to Exit";

        DrawText(
            exitText,
            (screenWidth - MeasureText(exitText, 25)) / 2,
            420,
            25,
            WHITE
        );
    }
    else if (paused)
    {
        DrawRectangle(
            0, 0,
            screenWidth, screenHeight,
            Fade(BLACK, 0.6f)
        );

        const char* text = "PAUSED";
        int fontSize = 100;

        DrawText(
            text,
            (screenWidth - MeasureText(text, fontSize)) / 2,
            200,
            fontSize,
            RED
        );

        const char* resumeText = "Press SPACE to Resume";

        DrawText(
            resumeText,
            (screenWidth - MeasureText(resumeText, 25)) / 2,
            340,
            25,
            WHITE
        );
    }
}
