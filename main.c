#include "raylib.h"

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

#define BRICK_ROWS 5
#define BRICK_COLS 10

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Block Breaker");

    // 패들
    Rectangle paddle = {
        SCREEN_WIDTH/2 - 50,
        SCREEN_HEIGHT - 40,
        100,
        20
    };

    // 공
    Vector2 ball = {SCREEN_WIDTH/2, SCREEN_HEIGHT/2};
    Vector2 ballSpeed = {5, -5};
    float ballRadius = 10;

    // 블록
    Rectangle bricks[BRICK_ROWS][BRICK_COLS];
    bool active[BRICK_ROWS][BRICK_COLS];

    for(int row = 0; row < BRICK_ROWS; row++)
    {
        for(int col = 0; col < BRICK_COLS; col++)
        {
            bricks[row][col] = (Rectangle){
                col * 75 + 20,
                row * 35 + 40,
                70,
                30
            };

            active[row][col] = true;
        }
    }

    SetTargetFPS(60);

    while(!WindowShouldClose())
    {
        // 패들 이동
        if(IsKeyDown(KEY_LEFT))
            paddle.x -= 7;

        if(IsKeyDown(KEY_RIGHT))
            paddle.x += 7;

        if(paddle.x < 0)
            paddle.x = 0;

        if(paddle.x + paddle.width > SCREEN_WIDTH)
            paddle.x = SCREEN_WIDTH - paddle.width;

        // 공 이동
        ball.x += ballSpeed.x;
        ball.y += ballSpeed.y;

        // 벽 충돌
        if(ball.x <= ballRadius ||
           ball.x >= SCREEN_WIDTH - ballRadius)
        {
            ballSpeed.x *= -1;
        }

        if(ball.y <= ballRadius)
        {
            ballSpeed.y *= -1;
        }

        // 패들 충돌
        if(CheckCollisionCircleRec(ball, ballRadius, paddle))
        {
            ballSpeed.y *= -1;
        }

        // 블록 충돌
        for(int row = 0; row < BRICK_ROWS; row++)
        {
            for(int col = 0; col < BRICK_COLS; col++)
            {
                if(active[row][col] &&
                   CheckCollisionCircleRec(ball, ballRadius, bricks[row][col]))
                {
                    active[row][col] = false;
                    ballSpeed.y *= -1;
                }
            }
        }

        // 게임 오버
        if(ball.y > SCREEN_HEIGHT)
        {
            ball = (Vector2){SCREEN_WIDTH/2, SCREEN_HEIGHT/2};
            ballSpeed = (Vector2){5, -5};
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        // 블록 그리기
        for(int row = 0; row < BRICK_ROWS; row++)
        {
            for(int col = 0; col < BRICK_COLS; col++)
            {
                if(active[row][col])
                {
                    DrawRectangleRec(bricks[row][col], SKYBLUE);
                    DrawRectangleLinesEx(bricks[row][col], 1, BLACK);
                }
            }
        }

        // 패들
        DrawRectangleRec(paddle, DARKBLUE);

        // 공
        DrawCircleV(ball, ballRadius, RED);

        DrawText("Block Breaker", 10, 10, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
