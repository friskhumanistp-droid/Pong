#include <raylib.h>
#include <raymath.h>
#include<string>
using namespace std;
int pad1Score = 0;
int pad2Score = 0;
class Paddle1{
public:
    int width = 20;
    int height = 120;
    Vector2 Position = {10,GetScreenHeight()/2};
    float speed = 10;
    void ReadInputsandmove(){
        if (IsKeyDown(KEY_UP) ){
            if (Position.y > 4){
                Position.y -= speed;
            }
        }
        if (IsKeyDown(KEY_DOWN)){
            if ( Position.y < GetScreenHeight() -124){
                Position.y += speed;
            }
        }
    }
    void Draw(){
        DrawRectangle(Position.x,Position.y,width,height,GREEN);
    }
};
class Paddle2{
public:
    int width = 20;
    int height = 120;
    Vector2 Position = {GetScreenWidth() - 20,GetScreenHeight()/2};
    float speed = 10;
    void ReadInputsandmove(){
        if (IsKeyDown(KEY_I) ){
            if (Position.y > 4){
                Position.y -= speed;
            }
        }
        if (IsKeyDown(KEY_K)){
            if ( Position.y < GetScreenHeight() -124){
                Position.y += speed;
                }
            }
    }
    void Draw(){
        DrawRectangle(Position.x -10,Position.y ,width,height,ORANGE);
    }
};
class BorderY{
public:
    float BorderHeight = 5;
    float BorderWidth = GetScreenWidth();
    Vector2 Position1 = {0,1};
    Vector2 Position2 = {0,GetScreenHeight() -5};
    Vector2 Position3 = {0,1};

    void Draw(){
        DrawRectangle(0,1,BorderWidth,BorderHeight,WHITE);
        DrawRectangle(Position2.x,Position2.y,BorderWidth,BorderHeight,WHITE);
        DrawRectangle(Position3.x,Position3.y,5,GetScreenHeight(),WHITE);
        DrawRectangle(GetScreenWidth() - 5,Position3.y,5,GetScreenHeight(),WHITE);
    }

};
class Ball{

public:

    //Making the Ball Begin from the middle of screen:
    Vector2 Position = {GetScreenWidth()/2  ,GetScreenHeight()/2 };
    Vector2 Direction = {8.5,12.5};
    float radius = 10;

    void moveball(){
        //Initialize the Direction and the speed of the ball:
        Position.x += Direction.x;
        Position.y += Direction.y;

    }
    //Making the ball bouncing and that with Change the direction of the ball:
    void Bounce(){
        if (Position.y + radius -5 >= GetScreenHeight() || Position.y - radius + 5<= 0){
            Direction.y *= -1;

        }
        if (Position.x + radius >= GetScreenWidth()){
            Direction.x *= -1;
            pad1Score++;

        }
        if (Position.x - radius <= 0){
            Direction.x *= -1;
            pad2Score++;

        }

    }

    void Collide_With_Paddle1(Paddle1& pad){
        Rectangle paddleRect = {
            pad.Position.x,
            pad.Position.y,
            (float)pad.width,
            (float)pad.height
        };

        if (CheckCollisionCircleRec(Position, radius, paddleRect) && Direction.x < 0){
            Position.x = pad.Position.x + pad.width + radius;
            Direction.x *= -1;
        }
    }

    void Collide_With_Paddle2(Paddle2& pad2){
        Rectangle paddleRect = {
            pad2.Position.x,
            pad2.Position.y,
            (float)pad2.width,
            (float)pad2.height
        };

        if (CheckCollisionCircleRec(Position, radius, paddleRect) && Direction.x > 0){
            Position.x = pad2.Position.x - radius;
            Direction.x *= -1;
        }
    }
    void Draw(){
        DrawCircle(Position.x ,Position.y ,radius,BLUE);
    }
};

//This is the game Manager:
class GameManager{
public:

    Paddle1 paddle = Paddle1();
    Paddle2 paddle2 = Paddle2();
    Ball ball = Ball();
    BorderY by = BorderY();
    void Update(){
        ball.Bounce();
        ball.moveball();
        paddle.ReadInputsandmove();
        ball.Collide_With_Paddle1(paddle);
        ball.Collide_With_Paddle2(paddle2);
        paddle2.ReadInputsandmove();
    }
    void Draw(){
        ball.Draw();
        by.Draw();
        paddle.Draw();
        paddle2.Draw();
        DrawText(TextFormat("%d",pad1Score),GetScreenWidth()/2 - 100, 50,60,WHITE);
        DrawText(TextFormat("%d",pad2Score),GetScreenWidth()/2 + 50, 50,60,WHITE);
    }
};

int main()
{

    int screenWidth = 576;
    int screenHeight = 576;

    InitWindow(screenWidth, screenHeight, "Pong");

    SetTargetFPS(60);
    GameManager game = GameManager();
    while (!WindowShouldClose())
    {
        game.Update();
        BeginDrawing();
        game.Draw();
        ClearBackground(BLACK);
        EndDrawing();

    }
    CloseWindow();

    return 0;
}
