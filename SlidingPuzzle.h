#pragma once
#include "raylib.h"

class SlidingPuzzle
{
public:
    static const int screenWidth = 540;
    static const int screenHeight = 640;
    static const int TileSize = 132;

    int tiles[9] = {};
    int empty = 8;
    int moves = 0;
    bool letters = false;
    bool won = false;

    int slideFrom = 0;
    int slideTo = 0;
    float slideTime = 0.0f;

    Rectangle modeButton = { 72, 552, 190, 52 };
    Rectangle shuffleButton = { 278, 552, 190, 52 };

    void Main();
    void Start();
    void Update();
    void Draw();
    bool CanMove(int index);
    bool IsSolved();
    Rectangle TileBox(int index);
    void DrawButton(Rectangle box, const char* text);
};
