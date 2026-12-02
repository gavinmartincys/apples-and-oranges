#include <curses.h>
#include <stdlib.h>
#include <time.h>

// Board settings

static int WIDTH          = 20;  // playable columns
static int HEIGHT         = 20;  // playable rows
static int INITIAL_LENGTH = 3;   // starting length, including head

static char HEAD  = '@';
static char BODY  = 'o';
static char APPLE = '*';
static char WALL  = '#';

struct Position {
    int row;
    int col;
};


int main(void)
{
    switch (key) {
    case KEY_UP:    if (direction != DIR_DOWN)  direction = DIR_UP;    break;
    case KEY_DOWN:  if (direction != DIR_UP)    direction = DIR_DOWN;  break;
    case KEY_LEFT:  if (direction != DIR_RIGHT) direction = DIR_LEFT;  break;
    case KEY_RIGHT: if (direction != DIR_LEFT)  direction = DIR_RIGHT; break;
    case 'q':       gameOver = 1;                                      break;
}


    struct Position snake[20 * 20];   // snake[0] is the head; room to fill the pit
    int snakeLength = INITIAL_LENGTH;
    struct Position apple;
    int isOnSnake;                    // 1 if the apple's spot is taken by the snake
    int row, col, i;

    srand((unsigned int)time(NULL));

    /* Snake: head in the middle of the pit, body trailing to the left. */
    for (i = 0; i < snakeLength; i++) {
        snake[i].row = HEIGHT / 2;
        snake[i].col = WIDTH / 2 - i;
    }

    /* Apple: pick a random spot anywhere in the pit. If it lands on the
     * snake, pick again until it doesn't. */
    do {
        apple.row = rand() % HEIGHT;
        apple.col = rand() % WIDTH;

        isOnSnake = 0;
        for (i = 0; i < snakeLength; i++) {
            if (snake[i].row == apple.row && snake[i].col == apple.col) {
                isOnSnake = 1;
            }
        }
    } while (isOnSnake);

    /* Start curses. */
    initscr();
    cbreak();
    noecho();
    curs_set(0);

    /* Border. Screen row/col = pit row/col + 1 because the border
     * takes row/col 0. */
    for (col = 0; col < WIDTH + 2; col++) {
        mvaddch(0, col, WALL);
        mvaddch(HEIGHT + 1, col, WALL);
    }
    for (row = 0; row < HEIGHT + 2; row++) {
        mvaddch(row, 0, WALL);
        mvaddch(row, WIDTH + 1, WALL);
    }

    /* Apple */
    mvaddch(apple.row + 1, apple.col + 1, APPLE);

    /* Snake: body first, then the head */
    for (i = 1; i < snakeLength; i++) {
        mvaddch(snake[i].row + 1, snake[i].col + 1, BODY);
    }
    mvaddch(snake[0].row + 1, snake[0].col + 1, HEAD);

    mvprintw(HEIGHT + 3, 0, "Press any key to exit...");
    refresh();

    getch();
    endwin();
    return 0;
}
