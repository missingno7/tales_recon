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
extern struct Snake G_h01_A464[6];

/* The original leaves here; the compiler still wrote out the rest. */
F_h11_66FE(number, who)
int number, who;
{
    struct Snake *snake;

    snake = &G_h01_A464[number];
    snake->animation.draws = 2;
    if (!snake->animation.redrawn_by || who == OF_SNAKE)
        snake->animation.redrawn_by = who;
    return;
    if (who == OF_SNAKE) {
        if (snake->state == SNAKE_BITES)
            F_h11_4696(snake->x, snake->y, 48, 56, 8);
        if (snake->tile)
            F_h11_5962(snake->tile, OF_SNAKE);
        if (snake->other_tile)
            F_h11_5962(snake->other_tile, OF_SNAKE);
    }
}
