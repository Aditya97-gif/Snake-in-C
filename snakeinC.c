#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_SNAKE_SIZE 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point body[MAX_SNAKE_SIZE];
    int length;
    int dx, dy;
} Snake;

void init_snake(Snake *snake) {
    snake->length = 3;
    snake->body[0].x = WIDTH / 2;
    snake->body[0].y = HEIGHT / 2;
    snake->body[1].x = WIDTH / 2 - 1;
    snake->body[1].y = HEIGHT / 2;
    snake->body[2].x = WIDTH / 2 - 2;
    snake->body[2].y = HEIGHT / 2;
    snake->dx = 1;
    snake->dy = 0;
}

void draw_borders() {
    for (int i = 0; i <= WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT, i, "#");
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH, "#");
    }
}

void draw_snake(Snake *snake) {
    for (int i = 0; i < snake->length; i++) {
        mvprintw(snake->body[i].y, snake->body[i].x, i == 0 ? "O" : "o");
    }
}

void draw_food(Point food) {
    mvprintw(food.y, food.x, "*");
}

int check_collision(Snake *snake) {
    // Wall collision
    if (snake->body[0].x == 0 || snake->body[0].x == WIDTH ||
        snake->body[0].y == 0 || snake->body[0].y == HEIGHT)
        return 1;
    // Self collision
    for (int i = 1; i < snake->length; i++) {
        if (snake->body[0].x == snake->body[i].x && snake->body[0].y == snake->body[i].y)
            return 1;
    }
    return 0;
}

void move_snake(Snake *snake, int grow) {
    for (int i = snake->length - 1; i > 0; i--) {
        snake->body[i] = snake->body[i - 1];
    }
    snake->body[0].x += snake->dx;
    snake->body[0].y += snake->dy;
    if (grow) {
        if (snake->length < MAX_SNAKE_SIZE)
            snake->length++;
    }
}

int main() {
    initscr();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    noecho();
    srand(time(0));

    Snake snake;
    init_snake(&snake);

    Point food;
    food.x = rand() % (WIDTH - 2) + 1;
    food.y = rand() % (HEIGHT - 2) + 1;

    int score = 0;
    int game_over = 0;

    while (!game_over) {
        clear();
        draw_borders();
        draw_snake(&snake);
        draw_food(food);
        mvprintw(HEIGHT + 1, 0, "Score: %d", score);

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                if (snake.dy != 1) { snake.dx = 0; snake.dy = -1; }
                break;
            case KEY_DOWN:
                if (snake.dy != -1) { snake.dx = 0; snake.dy = 1; }
                break;
            case KEY_LEFT:
                if (snake.dx != 1) { snake.dx = -1; snake.dy = 0; }
                break;
            case KEY_RIGHT:
                if (snake.dx != -1) { snake.dx = 1; snake.dy = 0; }
                break;
            case 'q':
            case 'Q':
                game_over = 1;
                continue;
        }

        int grow = 0;
        if (snake.body[0].x == food.x && snake.body[0].y == food.y) {
            score += 10;
            grow = 1;
            food.x = rand() % (WIDTH - 2) + 1;
            food.y = rand() % (HEIGHT - 2) + 1;
        }

        move_snake(&snake, grow);

        if (check_collision(&snake)) {
            game_over = 1;
        }

        refresh();
        usleep(120000);
    }

    clear();
    mvprintw(HEIGHT / 2, (WIDTH - 10) / 2, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, (WIDTH - 18) / 2, "Final Score: %d", score);
    mvprintw(HEIGHT / 2 + 2, (WIDTH - 26) / 2, "Press any key to exit...");
    nodelay(stdscr, FALSE);
    getch();
    endwin();
    return 0;
}