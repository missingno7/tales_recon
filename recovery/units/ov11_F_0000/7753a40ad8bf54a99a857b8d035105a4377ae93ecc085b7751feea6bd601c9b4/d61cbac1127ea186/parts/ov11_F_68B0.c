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
#define SNAKE_WAITS 20
#define OF_SNAKE 8
#define COLUMN_WIDTH 53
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
extern struct Sprite *G_h01_9F7E;
extern struct Step G_h01_9EAC[6];

F_h11_68B0()
{
    struct Snake *snake;
    int i;

    i = 0;
    do {
        G_h01_9EAC[i].sprite = G_h01_9F7E;
        ++i;
    } while (i < 6);
    G_h01_9EAC[0].frame = 0;
    G_h01_9EAC[1].frame = 1;
    G_h01_9EAC[1].duration = 1;
    G_h01_9EAC[2].frame = 2;
    G_h01_9EAC[2].duration = 1;
    G_h01_9EAC[3].frame = 3;
    G_h01_9EAC[3].duration = 4;
    G_h01_9EAC[4].frame = 2;
    G_h01_9EAC[4].duration = 1;
    G_h01_9EAC[5].frame = 1;
    G_h01_9EAC[5].duration = 1;
    i = 1;
    do {
        snake = &G_h01_A464[i];
        snake->x = snake->column * COLUMN_WIDTH;
        snake->y = snake->row * 32 + 33;
        snake->state = SNAKE_WAITS;
        snake->countdown = 20;
        F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
        ++i;
    } while (i < 6);
}
