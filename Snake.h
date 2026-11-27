#pragma once
#include <vector>
#include <tuple>
#include "raylib.h"

using namespace std;

class Snake
{
public:
    static constexpr int TileSize = 71;
    static const int screenWidth = 800;
    static const int screenHeight = 600;

    Vector2 borderGap = Vector2{
        (float)(screenWidth % TileSize),
        (float)(screenHeight % TileSize)
    };

    int maxRow = screenWidth / TileSize - 1;
    int maxCol = screenHeight / TileSize - 1;

    Vector2 min = Vector2{
        borderGap.x / 2,
        borderGap.y / 2
    };

    Vector2 max = Vector2{
        screenWidth - borderGap.x / 2,
        screenHeight - borderGap.y / 2
    };

    Vector2 indexToScreen(bool random = false, int r = -1, int c = -1)
    {
        tuple<int, int> rowCol{ 0, 0 };

        if (random)
        {
            rowCol = {
                GetRandomValue(0, maxRow),
                GetRandomValue(0, maxCol)
            };
        }
        else
        {
            rowCol = { r, c };
        }

        int row = get<0>(rowCol);
        int col = get<1>(rowCol);

        if (row > maxRow || col > maxCol ||
            row < 0 || col < 0)
        {
            return Vector2{ 0, 0 };
        }

        float x = min.x + row * TileSize;
        float y = min.y + col * TileSize;

        return Vector2{ x, y };
    }

    struct Line
    {
        Vector2 start;
        Vector2 end;

        Line(Vector2 s, Vector2 e)
        {
            start = s;
            end = e;
        }

        void Draw()
        {
            DrawLineV(start, end, LIGHTGRAY);
        }
    };

    vector<Line> grid;

    struct Peice
    {
        Vector2 position = Vector2{ 0, 0 };

        Vector2 size = Vector2{
            (float)TileSize,
            (float)TileSize
        };

        Color color = DARKBLUE;

        void Draw()
        {
            DrawRectangleV(position, size, color);
        }
    };

    vector<Peice> player;
    Peice fruit;

    Vector2 speed = Vector2{ 0, 0 };
    Vector2 nextSpeed = Vector2{ 0, 0 };

    int framecount = 0;
    int score = 0;

    bool paused = false;
    bool gameOver = false;
    bool won = false;

    Sound eatSound{};
    Sound gameOverSound{};
    Music backgroundMusic{};

    bool eatSoundLoaded = false;
    bool gameOverSoundLoaded = false;
    bool musicLoaded = false;

    void Main();
    void Start();
    void Update();
    void SpawnFruit();
    void EndGame(bool victory = false);
};
