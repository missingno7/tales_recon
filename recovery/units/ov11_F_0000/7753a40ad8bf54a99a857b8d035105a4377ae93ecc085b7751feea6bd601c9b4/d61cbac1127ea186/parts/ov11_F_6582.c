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
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define STAND 5
#define SPLASH 6
#define LOST 7
#define CLIMB_FROM_HIPPO 12
#define KNOCKED 14
#define JUMP 18
#define REACH_UP 19
#define BITTEN 45
#define SNAKE_BITES 45
#define OF_SNAKE 8
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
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
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern struct Snake G_h01_A464[6];

/* A snake bites whoever comes close and throws off whoever stands on its branch. */
F_h11_6582(number)
int number;
{
    struct Snake *snake;
    int is_bitten;
    int x;
    int y;

    snake = G_h01_A464 + number;
    is_bitten = 0;
    x = PLAYER_MIDDLE_X;
    y = G_h01_94C0 + 16;
    if (G_h01_94AE == REACH_UP)
        y += 8;
    else if (G_h01_94AE == JUMP)
        x -= 16;
    if (snake->state != SNAKE_BITES && G_h01_94AE != FALL && G_h01_94AE != SPLASH && G_h01_94AE != LOST) {
        if (F_h11_25F8(snake->x + 16, snake->y, x, y, snake->x + 48, snake->y + 56) != 0) {
            if (G_h01_94B6 != 0) {
                G_h01_94B6 = 0;
                G_h01_94D4 = 0;
            }
            G_h01_94AE = BITTEN;
            F_h11_4B0C(G_h01_94AE);
            snake->state = SNAKE_BITES;
            F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_BITES, snake->x, snake->y);
            F_h00_57D2(98);
            G_h01_8A3C = 3;
            is_bitten = 1;
        } else if (snake->column == G_h01_94BA && PLAYER_FEET_ROW == snake->row &&
                   (G_h01_94AE == CLIMB_FROM_HIPPO || G_h01_94AE == WALK || G_h01_94AE == STAND)) {
            G_h01_94AE = KNOCKED;
            F_h11_4B0C(KNOCKED);
        }
    }
    return is_bitten;
}
