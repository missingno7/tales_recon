struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define FALL 2
#define SNAKE_WAITS 20
#define SNAKE_BITES 45
#define OF_SNAKE 8
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern struct Snake G_h01_A464[6];
extern int F_h11_45EC();

/* After the bite the player falls. */
F_h11_6486(number)
int number;
{
    struct Snake *snake;

    snake = &G_h01_A464[number];
    snake->countdown--;
    switch (snake->state) {
    case SNAKE_WAITS:
        break;
    case SNAKE_BITES:
        G_h01_8A3C = 3;
        if (F_h11_45EC(&snake->animation)) {
            snake->state = SNAKE_WAITS;
            F_h11_66FE(number, OF_SNAKE);
            F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
            G_h01_94AE = FALL;
            F_h11_4B0C(FALL);
        } else {
            F_h11_66FE(number, OF_SNAKE);
            F_h11_4474(OF_SNAKE, &snake->animation);
        }
        break;
    }
    if (G_h01_8A3C != 0)
        F_h11_66FE(number, OF_SNAKE);
    if (snake->countdown <= 0)
        snake->countdown = 20;
}
