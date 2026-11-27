#include "SlidingPuzzle.h"
#include <cstdlib>

void SlidingPuzzle::Main()
{
    InitWindow(screenWidth, screenHeight, "Sliding Puzzle");
    SetTargetFPS(60);
    Start();

    while (!WindowShouldClose())
    {
        Update();

        BeginDrawing();
        ClearBackground(Color{ 245, 242, 232, 255 });
        Draw();
        EndDrawing();
    }

    CloseWindow();
}

bool SlidingPuzzle::CanMove(int index)
{
    int rowDistance = std::abs(index / 3 - empty / 3);
    int colDistance = std::abs(index % 3 - empty % 3);
    return rowDistance + colDistance == 1;
}

bool SlidingPuzzle::IsSolved()
{
    for (int i = 0; i < 8; i++)
    {
        if (tiles[i] != i + 1)
            return false;
    }

    return tiles[8] == 0;
}

void SlidingPuzzle::Start()
{
    for (int i = 0; i < 8; i++)
        tiles[i] = i + 1;

    empty = 8;
    tiles[empty] = 0;
    moves = 0;
    won = false;
    slideTime = 0.0f;

    int lastEmpty = -1;

    do
    {
        for (int step = 0; step < 30; step++)
        {
            int choices[4];
            int count = 0;

            for (int i = 0; i < 9; i++)
            {
                if (CanMove(i) && i != lastEmpty)
                {
                    choices[count] = i;
                    count++;
                }
            }

            int next = choices[GetRandomValue(0, count - 1)];
            tiles[empty] = tiles[next];
            tiles[next] = 0;
            lastEmpty = empty;
            empty = next;
        }
    } while (IsSolved());
}

Rectangle SlidingPuzzle::TileBox(int index)
{
    float x = (float)(72 + (index % 3) * TileSize);
    float y = (float)(130 + (index / 3) * TileSize);
    return Rectangle{ x + 3, y + 3, TileSize - 6, TileSize - 6 };
}

void SlidingPuzzle::Update()
{
    if (slideTime > 0.0f)
        slideTime -= GetFrameTime();

    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        return;

    Vector2 mouse = GetMousePosition();

    if (CheckCollisionPointRec(mouse, modeButton))
    {
        letters = !letters;
        return;
    }

    if (CheckCollisionPointRec(mouse, shuffleButton))
    {
        Start();
        return;
    }

    if (won || slideTime > 0.0f)
        return;

    for (int i = 0; i < 9; i++)
    {
        if (CanMove(i) && CheckCollisionPointRec(mouse, TileBox(i)))
        {
            slideFrom = i;
            slideTo = empty;
            slideTime = 0.12f;
            tiles[empty] = tiles[i];
            tiles[i] = 0;
            empty = i;
            moves++;
            won = IsSolved();
            break;
        }
    }
}

void SlidingPuzzle::DrawButton(Rectangle box, const char* text)
{
    Color color = DARKBLUE;
    if (CheckCollisionPointRec(GetMousePosition(), box))
        color = BLUE;

    DrawRectangleRounded(box, 0.2f, 6, color);
    int x = (int)(box.x + (box.width - MeasureText(text, 22)) / 2);
    DrawText(text, x, (int)box.y + 15, 22, RAYWHITE);
}

void SlidingPuzzle::Draw()
{
    DrawText("Sliding Puzzle", 72, 32, 38, DARKBLUE);
    const char* scoreText = TextFormat("Moves: %d", moves);
    DrawText(scoreText, 468 - MeasureText(scoreText, 20), 46, 20, DARKGRAY);

    const char* goal = letters ? "Order A to H. Leave the last space empty."
                               : "Order 1 to 8. Leave the last space empty.";
    if (won)
        DrawText("You solved it!", 72, 91, 23, DARKGREEN);
    else
        DrawText(goal, 72, 93, 18, DARKGRAY);

    Rectangle board = { 69, 127, 402, 402 };
    DrawRectangleRounded(board, 0.04f, 6, Color{ 202, 210, 202, 255 });

    for (int i = 0; i < 9; i++)
    {
        if (tiles[i] == 0)
            continue;

        Rectangle box = TileBox(i);
        if (i == slideTo && slideTime > 0.0f)
        {
            Rectangle from = TileBox(slideFrom);
            box.x += (from.x - box.x) * slideTime / 0.12f;
            box.y += (from.y - box.y) * slideTime / 0.12f;
        }

        Color color = Color{ 35, 100, 100, 255 };
        if (!won && CanMove(i) && CheckCollisionPointRec(GetMousePosition(), box))
            color = Color{ 45, 126, 122, 255 };

        DrawRectangleRounded(box, 0.15f, 6, color);

        char label[2] = {};
        if (letters)
            label[0] = (char)('A' + tiles[i] - 1);
        else
            label[0] = (char)('0' + tiles[i]);

        int x = (int)(box.x + (box.width - MeasureText(label, 58)) / 2);
        int y = (int)(box.y + (box.height - 58) / 2);
        DrawText(label, x, y, 58, RAYWHITE);
    }

    DrawButton(modeButton, letters ? "Use 123" : "Use ABC");
    DrawButton(shuffleButton, "Shuffle");
}
