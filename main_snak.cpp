
#include <graphics.h>
#include <conio.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>

// RETROSNAKE GAME

/* TASK 1: FOOD AND SCORE (MVC)
 TASK 2: COLORFUL REAL SNAKE SHAPE
 TASK 3: AUTOMATIC MOVEMENT
 TASK 4: PAUSE AND RESUME
 TASK 5: COLLISION DETECTION */

// GAME SETTINGS

int origin_x = 50;
int origin_y = 20;

int block_width = 30;
int block_height = 30;

int width = 20;
int height = 15;

const int MAX_SNAKE = 100;

// MODEL: SNAKE DATA

int snake[MAX_SNAKE][2] =
{
    {14, 11},
    {13, 11},
    {12, 11},
    {11, 11},
    {10, 11},
    {9, 11}
};

int snake_len = 6;

// FOOD AND SCORE

int food_x = 0;
int food_y = 0;

int score = 0;

// CONTROLLER DATA

int direction_x = 1;
int direction_y = 0;

bool game_paused = false;

// DRAW GAME BORDER

void DrawBorder()
{
    int left = origin_x - 2;
    int top = origin_y - 2;

    int right = origin_x + block_width * width + 2;
    int bottom = origin_y + block_height * height + 2;

    setcolor(WHITE);

    rectangle(left, top, right, bottom);
}

// SHOW SCORE

void ShowScore()
{
    char text[100];

    sprintf(text, "SCORE: %d", score);

    setcolor(WHITE);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);

    outtextxy(680, 40, text);
}

// CHECK SNAKE POSITION

bool IsSnakePosition(int x, int y)
{
    for (int i = 0; i < snake_len; i++)
    {
        if (snake[i][0] == x &&
            snake[i][1] == y)
        {
            return true;
        }
    }

    return false;
}

// CREATE FOOD

void CreateFood()
{
    do
    {
        food_x = rand() % width;
        food_y = rand() % height;

    }
    while (IsSnakePosition(food_x, food_y));
}

// DRAW FOOD

void DrawFood()
{
    int center_x = origin_x +
                   food_x * block_width +
                   block_width / 2;

    int center_y = origin_y +
                   food_y * block_height +
                   block_height / 2;

    setcolor(RED);

    setfillstyle(SOLID_FILL, RED);

    fillellipse(center_x, center_y, 11, 11);

    setcolor(YELLOW);

    circle(center_x, center_y, 11);
}

// DRAW SNAKE

void DrawSnake()
{
    int colors[] =
    {
        GREEN,
        LIGHTGREEN,
        CYAN,
        YELLOW,
        MAGENTA
    };

    // DRAW SNAKE BODY

    for (int i = snake_len - 1; i >= 1; i--)
    {
        int center_x = origin_x +
                       snake[i][0] * block_width +
                       block_width / 2;

        int center_y = origin_y +
                       snake[i][1] * block_height +
                       block_height / 2;

        int color_index = i % 5;

        setcolor(colors[color_index]);

        setfillstyle(SOLID_FILL, colors[color_index]);

        fillellipse(center_x, center_y, 16, 16);
    }

    // DRAW SNAKE HEAD

    int head_x = origin_x +
                 snake[0][0] * block_width +
                 block_width / 2;

    int head_y = origin_y +
                 snake[0][1] * block_height +
                 block_height / 2;

    setcolor(LIGHTGREEN);

    setfillstyle(SOLID_FILL, GREEN);

    fillellipse(head_x, head_y, 17, 17);

    // DRAW SNAKE EYES

    setcolor(WHITE);

    setfillstyle(SOLID_FILL, WHITE);

    int eye1_x = head_x;
    int eye1_y = head_y;

    int eye2_x = head_x;
    int eye2_y = head_y;

    if (direction_x == 1)
    {
        eye1_x += 6;
        eye2_x += 6;
        eye1_y -= 6;
        eye2_y += 6;
    }
    else if (direction_x == -1)
    {
        eye1_x -= 6;
        eye2_x -= 6;
        eye1_y -= 6;
        eye2_y += 6;
    }
    else if (direction_y == -1)
    {
        eye1_x -= 6;
        eye2_x += 6;
        eye1_y -= 6;
        eye2_y -= 6;
    }
    else if (direction_y == 1)
    {
        eye1_x -= 6;
        eye2_x += 6;
        eye1_y += 6;
        eye2_y += 6;
    }

    fillellipse(eye1_x, eye1_y, 3, 3);
    fillellipse(eye2_x, eye2_y, 3, 3);

    // BLACK PUPILS

    setcolor(BLACK);

    setfillstyle(SOLID_FILL, BLACK);

    fillellipse(eye1_x, eye1_y, 1, 1);
    fillellipse(eye2_x, eye2_y, 1, 1);
}

// CHECK MOVEMENT AND COLLISION

bool CanMove(int new_x, int new_y)
{
    // CHECK WALL COLLISION

    if (new_x < 0 || new_x >= width)
        return false;

    if (new_y < 0 || new_y >= height)
        return false;

    // CHECK SNAKE BODY COLLISION

    for (int i = 1; i < snake_len; i++)
    {
        if (new_x == snake[i][0] &&
            new_y == snake[i][1])
        {
            return false;
        }
    }

    return true;
}

// MOVE SNAKE

void MoveSnake()
{
    for (int i = snake_len - 1; i >= 1; i--)
    {
        snake[i][0] = snake[i - 1][0];

        snake[i][1] = snake[i - 1][1];
    }

    snake[0][0] += direction_x;

    snake[0][1] += direction_y;
}


// GROW SNAKE

void GrowSnake()
{
    if (snake_len < MAX_SNAKE)
    {
        snake[snake_len][0] =
            snake[snake_len - 1][0];

        snake[snake_len][1] =
            snake[snake_len - 1][1];

        snake_len++;
    }
}

// CHECK FOOD

bool EatFood()
{
    return snake[0][0] == food_x &&
           snake[0][1] == food_y;
}

// UPDATE FOOD AND SCORE

void UpdateFoodAndScore()
{
    if (EatFood())
    {
        score += 10;

        GrowSnake();

        CreateFood();
    }
}

// PAUSE SCREEN

void ShowPause()
{
    int center_x = origin_x +
                   (width * block_width) / 2;

    int center_y = origin_y +
                   (height * block_height) / 2;

    settextjustify(CENTER_TEXT, CENTER_TEXT);

    setcolor(YELLOW);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 4);

    outtextxy(center_x, center_y - 25, "GAME PAUSED");

    setcolor(WHITE);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);

    outtextxy(center_x, center_y + 30, "Press R to Resume");

    settextjustify(LEFT_TEXT, TOP_TEXT);
}

// KEYBOARD CONTROLLER

bool HandleInput()
{
    if (kbhit())
    {
        char input = getch();

        // QUIT GAME

        if (input == 'f' || input == 'F')
        {
            return false;
        }

        // PAUSE GAME

        if (input == 'p' || input == 'P')
        {
            game_paused = true;
            return true;
        }

        // RESUME GAME

        if (input == 'r' || input == 'R')
        {
            game_paused = false;
            return true;
        }

        // IGNORE MOVEMENT WHILE PAUSED

        if (game_paused)
        {
            return true;
        }

        // MOVE UP

        if ((input == 'w' || input == 'W') &&
            direction_y != 1)
        {
            direction_x = 0;
            direction_y = -1;
        }

        // MOVE DOWN

        else if ((input == 's' || input == 'S') &&
                 direction_y != -1)
        {
            direction_x = 0;
            direction_y = 1;
        }

        // MOVE LEFT

        else if ((input == 'a' || input == 'A') &&
                 direction_x != 1)
        {
            direction_x = -1;
            direction_y = 0;
        }

        // MOVE RIGHT

        else if ((input == 'd' || input == 'D') &&
                 direction_x != -1)
        {
            direction_x = 1;
            direction_y = 0;
        }
    }

    return true;
}

// GAME OVER SCREEN
void GameOver()
{
    int center_x = origin_x +
                   (width * block_width) / 2;

    int center_y = origin_y +
                   (height * block_height) / 2;

    settextjustify(CENTER_TEXT, CENTER_TEXT);

    // GAME OVER MESSAGE

    setcolor(RED);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 4);

    outtextxy(center_x, center_y - 40, "GAME OVER!");

    // FINAL SCORE

    char text[100];

    sprintf(text, "FINAL SCORE: %d", score);

    setcolor(YELLOW);

    settextstyle(TRIPLEX_FONT, HORIZ_DIR, 2);

    outtextxy(center_x, center_y + 20, text);

    // EXIT MESSAGE

    setcolor(WHITE);

    outtextxy(center_x, center_y + 65, "Press any key to exit");

    settextjustify(LEFT_TEXT, TOP_TEXT);
}



// MAIN FUNCTION

int main()
{
    srand(time(NULL));

    initwindow(900, 600, "RetroSnake Game");

    CreateFood();

    bool game_running = true;

    // GAME LOOP

    while (game_running)
    {
        // HANDLE KEYBOARD INPUT

        if (!HandleInput())
        {
            game_running = false;
            break;
        }

        // CLEAR OLD DRAWING

        cleardevice();

        // DRAW GAME

        DrawBorder();

        DrawFood();

        DrawSnake();

        ShowScore();

        // CHECK PAUSE

        if (game_paused)
        {
            ShowPause();

            delay(50);

            continue;
        }

        // CALCULATE NEW POSITION

        int new_x = snake[0][0] + direction_x;

        int new_y = snake[0][1] + direction_y;

        // CHECK COLLISION BEFORE MOVEMENT

        if (!CanMove(new_x, new_y))
        {
            game_running = false;
            break;
        }

        // AUTOMATIC MOVEMENT

        MoveSnake();

        // UPDATE FOOD AND SCORE

        UpdateFoodAndScore();

        // CONTROL GAME SPEED

        delay(400);
    }

    // DISPLAY FINAL GAME OVER SCREEN

    cleardevice();

    DrawBorder();

    GameOver();

    getch();

    closegraph();

    return 0;
}