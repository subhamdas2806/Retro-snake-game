#include "Header.hpp"

Color nokiabg = { 168, 205, 8,255 };
Color nokiagreen = { 52, 75, 4,255 };
int cellsize = 30;
int cellcount = 25;
int offset = 75;
double lastupdateTime = 0;

bool eventtrigger(double interval)
{
    double gametime = GetTime();
    if (gametime - lastupdateTime >= interval)
    {
        lastupdateTime = gametime;
        return true;
    }return false;
}

bool elementindeque(Vector2 element, deque<Vector2> deque)
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element)) return true;
        return false;
    }
}

class Food 
{
public:

    Texture2D texture;
    Vector2 position;

    Food(deque <Vector2> snakebody) 
    {
        Image image = LoadImage("E://projects//Fuckass-Snake-Game//Fuckass-Snake-Game//food.png");
        texture = LoadTextureFromImage(image);
        UnloadImage(image);
        position = randigeneratorPOS(snakebody);
    };

    ~Food() 
    {
        UnloadTexture(texture);
    };  

    void Draw()
    {
        DrawTexture(texture, offset + position.x * cellsize, offset + position.y * cellsize, WHITE);
    }

    Vector2 randicell()
    {
        float x = GetRandomValue(0, cellcount - 1);
        float y = GetRandomValue(0, cellcount - 1);
        return Vector2{ x, y };
    }

    Vector2 randigeneratorPOS(deque<Vector2> snakebody)
    {
        Vector2 postion = randicell();
        while (elementindeque(position, snakebody))
        {
            position = randicell();
        }return position;
    }

    
};

class Snake 
{
public:
    deque<Vector2> body = { Vector2{6,9},Vector2{5,9},Vector2{4,9} };
    Vector2 direction = { 1,0 };

    void Draw()
    {
        for (int i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle{ offset + x * cellsize , offset + y * cellsize , (float)cellsize , (float)cellsize };
            DrawRectangleRounded(segment,0.5,6, nokiagreen);
        };
    }
    void Update()
    {
        body.pop_back();
        body.push_front(Vector2Add(body[0], direction));

    }
};

class Game 
{
public:
    Snake snake = Snake();
    Food food = Food(snake.body);

    void Draw()
    {
        food.Draw();
        snake.Draw();
    }
    void Update()
    {
        snake.Update();
        foodcollision();
    }
    void foodcollision()
    {
        if (Vector2Equals(snake.body[0], food.position))
        {
            food.position = food.randigeneratorPOS(snake.body);
        }
    }
};

int main()
{
    cout << "game dev are retards" << endl;

    InitWindow(cellsize*cellcount, cellsize * cellcount, "fuckasswindow");
    SetTargetFPS(60);

    Game game = Game();

    
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(nokiabg);

//        DrawRectangleLinesEx(Rectangle{ (float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10 }, 5, nokiagreen);

        DrawText("retro snake", (GetScreenWidth() - MeasureText("retro snake", 30)) / 2, 20, 30, nokiagreen);

        if (IsKeyPressed(KEY_UP) && game.snake.direction.y !=1)
        {
            game.snake.direction = { 0,-1 };
        }
        if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1)
        {
            game.snake.direction = { 0,1 };
        }
        if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1)
        {
            game.snake.direction = { -1,0 };
        }
        if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1)
        {
            game.snake.direction = { 1,0 };
        }

        if (eventtrigger(0.2))
        {
            game.Update();
        }

        game.Draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
