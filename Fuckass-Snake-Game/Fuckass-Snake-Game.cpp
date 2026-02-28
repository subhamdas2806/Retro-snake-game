#include "Header.hpp"


double lastupdateTime = 0; // it keeps record of the last update time and helps in comparing with the current time

static bool allowmore = false;// so that every tick only allow one input

bool elementindeque(Vector2 element, deque<Vector2> deque) // basically used to check if the food position in under the snakes body AND self collision
{
    for (unsigned int i = 0; i < deque.size(); i++)
    {
        if (Vector2Equals(deque[i], element))//Vector2Equal raymath func to check both elements
        {
            return true;
        }
    }return false;
}

bool eventtrigger(double interval)
{
    double currentTime = GetTime(); //gettime- raylib func, it gets the time since the game started
    if (currentTime - lastupdateTime >= interval)
    {
        lastupdateTime = currentTime;
        return true;
    }return false;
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
    bool addSegment = false;

    void Draw()
    {
        for (unsigned int i = 0; i < body.size(); i++)
        {
            float x = body[i].x;
            float y = body[i].y;
            Rectangle segment = Rectangle  //Rectangle in raylib needs: x position, y position, width, height
            {
                offset + x * cellsize,
                offset + y * cellsize,
                (float)cellsize,
                (float)cellsize 
            };
            DrawRectangleRounded(segment,0.5,6, nokiagreen);
        };
    }
    void Update()
    {
    //   new head = old head position + direction vector
    //   e.g. head at (6,9) moving right {1,0} → new head at (7,9)
    //   then Add the new head to the FRONT of the list.
    //  then Remove the old tail from the BACK of the list.
    //  If addSegment is true, we skip keeping the old tail
        body.push_front(Vector2Add(body[0], direction));

        if(addSegment == true)
        {
            addSegment = false;
        }else
        {
            body.pop_back();
        }
    }

    void Reset()
    {
        body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}}; // Back to 3 segments
        direction = {1, 0}; // Back to moving right
    }
};

class Game 
{
public:    

    Snake snake = Snake();
    Food food = Food(snake.body);
    bool running = true;
    int score =0;
    Sound eatSound;
    Sound wallSound;
    Game()
    {
        InitAudioDevice();
        
    }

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
