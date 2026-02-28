#include "Header.hpp"


double lastupdateTime = 0; // it keeps record of the last update time and helps in comparing with the current time

static bool allowMove = false;// so that every tick only allow one input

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
        float x = GetRandomValue(0, cellCount  - 1);
        float y = GetRandomValue(0, cellCount  - 1);
        return Vector2{ x, y };
    }

    Vector2 randigeneratorPOS(deque<Vector2> snakebody)
    {
        Vector2 position = randicell();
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
        eatSound = LoadSound("Sounds/eat.mp3");
        wallSound = LoadSound("Sounds/wall.mp3");
    }

    ~Game()
    {
        UnloadSound(eatSound);  // Free the eat sound from memory
        UnloadSound(wallSound); // Free the wall sound from memory
        CloseAudioDevice();     // Turn off the audio system
    }

    

    void Draw()
    {
        food.Draw();
        snake.Draw();
    }

    void Update()
    {
        if (running) // Only update if the game is active, not paused
        {
            snake.Update();            // Move the snake one step
            CheckCollisionWithFood();  // Did the snake reach the food?
            CheckCollisionWithEdges(); // Did the snake hit a wall?
            CheckCollisionWithTail();  // Did the snake hit itself?
        }
    }

    void CheckCollisionWithFood()
    {
        if (Vector2Equals(snake.body[0], food.position))
        {
            // Food was eaten! Move it somewhere new that isn't on the snake.
            food.position    = food.randigeneratorPOS(snake.body);

            // Mark that the snake should grow on the next movement update.
            snake.addSegment = true;

            score++;                 // Player gets a point
            PlaySound(eatSound);     // Play the crunch/eat sound
        }
    }

    void CheckCollisionWithEdges()
    {
        // Check left and right walls
        if (snake.body[0].x == cellCount || snake.body[0].x == -1)
        {
            GameOver(); // Head is off the left or right edge
        }
        // Check top and bottom walls
        if (snake.body[0].y == cellCount || snake.body[0].y == -1)
        {
            GameOver(); // Head is off the top or bottom edge
        }
    }

    void GameOver()
    {
        snake.Reset();                                     // Put the snake back to start
        food.position = food.randigeneratorPOS(snake.body); // Move food somewhere new
        running       = false;                             // Pause the game
        score         = 0;                                 // Wipe the score
        PlaySound(wallSound);                              // Play the death sound
    }

    void CheckCollisionWithTail()
    {
        deque<Vector2> headlessBody = snake.body; // Copy the whole body list
        headlessBody.pop_front();                 // Remove the head from the copy

        // Is the head's position anywhere in the tail segments?
        if (elementindeque(snake.body[0], headlessBody))
        {
            GameOver(); // Head is touching the body — snake ate itself!
        }
    }

};

int main()
{
    cout << "Starting the game..." << endl;

    InitWindow(2 * offset + cellsize * cellCount,
               2 * offset + cellsize * cellCount,
               "Retro Snake");

    SetTargetFPS(60);

    Game game = Game();

    while (WindowShouldClose() == false)
    {
        BeginDrawing();

        if (eventtrigger(0.2))
        {
            allowMove = true;
            game.Update();
        }

        if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1 && allowMove)
        {
            game.snake.direction = {0, -1};
            game.running         = true;
            allowMove            = false;
        }

        if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1 && allowMove)
        {
            game.snake.direction = {0, 1};
            game.running         = true;
            allowMove            = false;
        }

        if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1 && allowMove)
        {
            game.snake.direction = {-1, 0};
            game.running         = true;
            allowMove            = false;
        }

        if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1 && allowMove)
        {
            game.snake.direction = {1, 0};
            game.running         = true;
            allowMove            = false;
        }

        ClearBackground(nokiabg);

        DrawRectangleLinesEx(
            Rectangle{
                (float)offset - 5,
                (float)offset - 5,
                (float)cellsize * cellCount + 10,
                (float)cellsize * cellCount + 10
            },
            5,
            nokiagreen
        );

        DrawText("Retro Snake", offset - 5, 20, 40, nokiagreen);

        DrawText(TextFormat("%i", game.score),
                 offset - 5,
                 offset + cellsize * cellCount + 10,
                 40,
                 nokiagreen);

        game.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}