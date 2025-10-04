#include "raylib.h"
#include "raymath.h"
#include <cstdlib>



inline float Random(float min, float max)
{
    return min + (rand() / ((float)RAND_MAX / (max - min)));
}

constexpr float SCREEN_WIDTH = 1200.0f;
constexpr float SCREEN_HEIGHT = 800.0f;
constexpr Vector2 CENTER{ SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };

constexpr float BALL_SIZE = 40.0f;

// Paddles can move half the screen height per-second
constexpr float PADDLE_SPEED = SCREEN_HEIGHT * 0.5f;
constexpr float PADDLE_WIDTH = 40.0f;
constexpr float PADDLE_HEIGHT = 80.0f;

struct Box
{
    float xMin;
    float xMax;
    float yMin;
    float yMax;
};

bool BoxOverlap(Box box1, Box box2)
{
    bool x = box1.xMax >= box2.xMin && box1.xMin <= box2.xMax;
    bool y = box1.yMax >= box2.yMin && box1.yMin <= box2.yMax;
    return x && y;
}

Rectangle BoxToRec(Box box)
{
    Rectangle rec;
    rec.x = box.xMin;
    rec.y = box.yMin;
    rec.width = box.xMax - box.xMin;
    rec.height = box.yMax - box.yMin;
    return rec;
}

Box BallBox(Vector2 position)
{
    Box box;
    box.xMin = position.x - BALL_SIZE * 0.5f;
    box.xMax = position.x + BALL_SIZE * 0.5f;
    box.yMin = position.y - BALL_SIZE * 0.5f;
    box.yMax = position.y + BALL_SIZE * 0.5f;
    return box;
}

Box PaddleBox(Vector2 position)
{
    Box box;
    box.xMin = position.x - PADDLE_WIDTH * 0.5f;
    box.xMax = position.x + PADDLE_WIDTH * 0.5f;
    box.yMin = position.y - PADDLE_HEIGHT * 0.5f;
    box.yMax = position.y + PADDLE_HEIGHT * 0.5f;
    return box;
}

void ResetBall(Vector2& position, Vector2& direction)
{
    position = CENTER;
    direction.x = rand() % 2 == 0 ? -1.0f : 1.0f;
    direction.y = 0.0f;
    direction = Vector2Rotate(direction, Random(0.0f, 360.0f) * DEG2RAD);
}

void DrawBall(Vector2 position, Color color)
{
    Box ballBox = BallBox(position);
    DrawRectangleRec(BoxToRec(ballBox), color);
}

void DrawPaddle(Vector2 position, Color color)
{
    Box paddleBox = PaddleBox(position);
    DrawRectangleRec(BoxToRec(paddleBox), color);
}

int main()
{
    Vector2 ballPosition;
    Vector2 ballDirection;
    ResetBall(ballPosition, ballDirection);

    Vector2 paddle1Position, paddle2Position;
    paddle1Position.x = SCREEN_WIDTH * 0.05f;
    paddle2Position.x = SCREEN_WIDTH * 0.95f;
    paddle1Position.y = paddle2Position.y = CENTER.y;
    

    int testScore = 0;
    int Score = 0;
    int Score2= 0;
    float ballspeed = 200.0f;

    Sound hitSound = LoadSound("smb_bump.wav");
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Pong");
    InitAudioDevice();
    SetTargetFPS(60);
    

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        float ballDelta = ballspeed * dt;
        float paddleDelta = PADDLE_SPEED * dt;

        // Move paddle with key input
        if (IsKeyDown(KEY_W))
            paddle1Position.y -= paddleDelta;
        if (IsKeyDown(KEY_S))
            paddle1Position.y += paddleDelta;

        // Increase/Decrease Speed with Key Input (Extra Feature)
        if (IsKeyPressed(KEY_E))
            ballspeed += 100;
        if (IsKeyPressed(KEY_Q))
            ballspeed -= 100;
        // At first the speed increase was very janky but once replaced delta speed with a speed varible, it worked
        // I also had a funny moment where I thought it still didn't work at first but I was pressing the wrong key so nothing happened 
        // until Connor pressed the E key and then it worked while I accidentely pressed a different key


        // Mirror paddle 1 for now
        paddle2Position.y = paddle1Position.y;

        float phh = PADDLE_HEIGHT * 0.5f;
        paddle1Position.y = Clamp(paddle1Position.y, phh, SCREEN_HEIGHT - phh);
        paddle2Position.y = Clamp(paddle2Position.y, phh, SCREEN_HEIGHT - phh);

        // Change the ball's direction on-collision
        Vector2 ballPositionNext = ballPosition + ballDirection * ballDelta;
        Box ballBox = BallBox(ballPositionNext);
        Box paddle1Box = PaddleBox(paddle1Position);
        Box paddle2Box = PaddleBox(paddle2Position);

        // TODO -- increment the scoring player's score after they've touched the ball and the ball goes too far right/left
        testScore++;
        if (ballBox.xMin < 0.0f || ballBox.xMax > SCREEN_WIDTH)
        {
            ballDirection.x *= -1.0f;
            ResetBall(ballPosition, ballDirection);
            Score++;

        }

        if (ballBox.xMin < 0.0f || ballBox.xMax > SCREEN_WIDTH)
        {
            ballDirection.x *= -1.0f;
            ResetBall(ballPosition, ballDirection);
            Score2++;

        }

        if (ballBox.yMin < 0.0f || ballBox.yMax > SCREEN_HEIGHT)
        {
            ballDirection.y *= -1.0f;
            PlaySound(hitSound);
        }
        if (BoxOverlap(ballBox, paddle1Box) || BoxOverlap(ballBox, paddle2Box))
        {
            ballDirection.x *= -1.0f;
            PlaySound(hitSound);
        }

        // Update ball position after collision resolution, then render
        ballPosition = ballPosition + ballDirection * ballDelta;

        BeginDrawing();
        ClearBackground(BLACK);
        DrawBall(ballPosition, WHITE);
        DrawPaddle(paddle1Position, WHITE);
        DrawPaddle(paddle2Position, WHITE);

        // Text format requires you to put a '%i' wherever you want an integer, then add said integer after the comma
        const char* testScoreText = TextFormat("Test Score: %i ", testScore);

        const char* ScoreText = TextFormat("Score: %i ", Score);

        const char* ScoreText2 = TextFormat("Score2: %i ", Score2); 

        const char* Playerwin1 = TextFormat("Player 1 Wins! ");

        const char* Playerwin2 = TextFormat("Player 2 Wins! ");


        // We can measure our text for more exact positioning. This puts our score in the center of our screen!
        DrawText(testScoreText, SCREEN_WIDTH * 0.5f - MeasureText(testScoreText, 20) * 0.5f, 50, 20, BLUE);

        DrawText(ScoreText, SCREEN_WIDTH * 0.5f - MeasureText(ScoreText, 100) * 0.5f, 100, 20, BLUE);

        DrawText(ScoreText2, SCREEN_WIDTH * 0.5f - MeasureText(ScoreText2, 0) * 0.5f, 100, 20, BLUE);

        if (Score > 4) 
        {
            DrawText(Playerwin1, SCREEN_WIDTH * 0.5f - MeasureText(Playerwin1, 100) * 0.5f, 200, 30, BLUE);
        }

        if (Score2 > 4)
        {
            DrawText(Playerwin2, SCREEN_WIDTH * 0.5f - MeasureText(Playerwin2, 400) * 0.5f, 200, 30, BLUE);
        }

        EndDrawing();

        
    }

    UnloadSound(hitSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}