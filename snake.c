#include <curses.h>
#include <stdlib.h>
#include <time.h>

// Board settings

static int WIDTH          = 20;  // playable columns
static int HEIGHT         = 20;  // playable rows
static int INITIAL_LENGTH = 3;   // starting length, including head
static int MOVE_DELAY     = 150; // how fast the snake moves in milliseconds

static char HEAD  = '@';
static char BODY  = 'o';
static char APPLE = '*';
static char WALL  = '#';

// Directions

int NO_DIRECTION = -1;
int DIR_UP       = 0;
int DIR_DOWN     = 1;
int DIR_LEFT     = 2;
int DIR_RIGHT    = 3;

struct Position {
    int row;
    int col;
};


int main(void)
{
    struct Position snake[20 * 20];   // snake[0] is the head; room to fill the pit
    int snakeLength = INITIAL_LENGTH;
    struct Position apple;
    struct Position nextHead;         // where the head will be after this move
    int needNewApple = 1;             // 1 when an apple has to be placed
    int ateApple;                     // 1 if the head lands on the apple this move
    int isOnSnake;                    // 1 if the apple's spot is taken by the snake
    int direction = DIR_RIGHT;        // which way the snake is moving
    int startDirection;               // direction at the start of this move
    int gameOver  = 0;                // set to 1 when the game should end
    int winLength = WIDTH + HEIGHT;   // half the perimeter of the pit as per directions
    int key;                          // last key the player pressed
    int row, col, i;

    srand((unsigned int)time(NULL)); // This makes a random number, to be used for the apple later

    // Snake spawns in the middle, and its body trails to the left
    for (i = 0; i < snakeLength; i++) {
        snake[i].row = HEIGHT / 2;
        snake[i].col = WIDTH / 2 - i;
    }

    // Start curses and keypad
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE); // this lets getch() return arrow keys like KEY_UP, KEY_DOWN
    nodelay(stdscr, TRUE); //this makes getch() error right away when no key is pressed

    // Game loop, the snake takes steps
    while (!gameOver) {

        // Spawn the apple in a random spot
        if (needNewApple) {
            do {
                apple.row = rand() % HEIGHT;
                apple.col = rand() % WIDTH;
                isOnSnake = 0;

                // Does the apple spawn on the snake? 
                for (i = 0; i < snakeLength; i++) {
                    if (snake[i].row == apple.row && snake[i].col == apple.col) {
                        isOnSnake = 1;
                    }
                }
            // If yes, try again
            } while (isOnSnake);
            needNewApple = 0;
        }

        // Input: read every key pressed since the last move
        startDirection = direction;
        while ((key = getch()) != ERR) {
            switch (key) {
            // The if statements make sure the snake can't turn inside out and kill itself
            case KEY_UP:    if (startDirection != DIR_DOWN)  direction = DIR_UP;    break;
            case KEY_DOWN:  if (startDirection != DIR_UP)    direction = DIR_DOWN;  break;
            case KEY_LEFT:  if (startDirection != DIR_RIGHT) direction = DIR_LEFT;  break;
            case KEY_RIGHT: if (startDirection != DIR_LEFT)  direction = DIR_RIGHT; break;
            case 'q':       endwin(); return 0;   // quit right away, no end screen
            }
        }

        // Take the current direction, and move the snake's head that direction by 1
        nextHead = snake[0];
        if (direction == DIR_UP) {
            nextHead.row--;
        } else if (direction == DIR_DOWN) {
            nextHead.row++;
        } else if (direction == DIR_LEFT) {
            nextHead.col--;
        } else if (direction == DIR_RIGHT) {
            nextHead.col++;
        }

        // Lose: the head would go past the border
        if (nextHead.row < 0 || nextHead.row >= HEIGHT ||
            nextHead.col < 0 || nextHead.col >= WIDTH) {
            gameOver = 1;
        }

        // Lose: the head would hit the body. The tail is skipped because it moves out of the way this step
        for (i = 0; i < snakeLength - 1; i++) {
            if (snake[i].row == nextHead.row && snake[i].col == nextHead.col) {
                gameOver = 1;
            }
        }

        // Stop before moving, so the snake stays where it crashed
        if (gameOver) {
            break;
        }

        // Eat the apple and grow
        ateApple = (nextHead.row == apple.row && nextHead.col == apple.col);
        if (ateApple && snakeLength < WIDTH * HEIGHT) {
            snakeLength++;
        }

        // Move the rest of the snake. Each body char takes the spot of the one in front of it
        for (i = snakeLength - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
        snake[0] = nextHead;

        if (ateApple) {
            needNewApple = 1;
        }

        // Win: the snake is as long as half the perimeter. The loop ends after this frame is drawn
        if (snakeLength >= winLength) {
            gameOver = 1;
        }

        // Wipes the previous frame so you only see the current snake and not an infinite trail
        erase();

        // Draw the border
        for (col = 0; col < WIDTH + 2; col++) {
            mvaddch(0, col, WALL);
            mvaddch(HEIGHT + 1, col, WALL);
        }
        for (row = 0; row < HEIGHT + 2; row++) {
            mvaddch(row, 0, WALL);
            mvaddch(row, WIDTH + 1, WALL);
        }

        // Draw the apple
        mvaddch(apple.row + 1, apple.col + 1, APPLE);

        // Draw the snake
        for (i = 1; i < snakeLength; i++) {
            mvaddch(snake[i].row + 1, snake[i].col + 1, BODY);
        }
        mvaddch(snake[0].row + 1, snake[0].col + 1, HEAD);

        mvprintw(HEIGHT + 3, 0, "Length: %d / %d", snakeLength, winLength);
        mvprintw(HEIGHT + 4, 0, "Arrow keys to turn, q to quit");
        refresh();

        // Uses the move delay to make sure the snake can't move too fast
        napms(MOVE_DELAY);
    }

    // Since gameOver is true, was it a win or a loss?

    if (snakeLength >= winLength) {
        mvprintw(HEIGHT / 2, WIDTH / 2, " YOU WIN! ");
    } else {
        mvprintw(HEIGHT / 2, WIDTH / 2, " GAME OVER ");
    }
    mvprintw(HEIGHT + 4, 0, "Press any key to exit...      ");
    refresh();

    nodelay(stdscr, FALSE);   // make getch() wait for a key again
    flushinp();               // ignore keys pressed during the game
    getch();

    endwin();
    return 0;
}
