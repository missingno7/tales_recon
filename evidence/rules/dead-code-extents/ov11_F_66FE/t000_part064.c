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
#define JUMP 18
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define BY_CAMERA 0
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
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
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern int G_h01_94B6;
extern struct Tile G_h01_8BEC[40];
extern int G_h01_7A92;

/* A platform starts to tilt when the player steps on it and rests again when he left. */
F_h11_5D14(number)
int number;
{
    struct Tile *platform;
    int x, y, must_be_drawn, state;

    platform = &G_h01_8BEC[number];
    must_be_drawn = 0;
    state = platform->state;
    switch (platform->state) {
    case PLATFORM_AT_REST:
        if (PLAYER_FEET_ROW == platform->row && platform->column == G_h01_94BA) {
            G_h01_94B4 = 1;
            G_h01_94D6 = number;
            state = PLATFORM_TILTS;
            must_be_drawn = 1;
        }
        break;
    case PLATFORM_TILTS:
        if ((platform->column != G_h01_94BA && G_h01_94AE != JUMP) || G_h01_94B6) {
            state = PLATFORM_AT_REST;
            G_h01_94B4 = 0;
            G_h01_94D6 = 0;
            G_h01_37F0 = 0;
            G_h01_37EE = 0;
            must_be_drawn = 1;
        } else {
            must_be_drawn = 1;
            F_h11_4474(PLATFORM_ANIMATION, &platform->animation);
        }
        break;
    default:
        break;
    }
    if (platform->state != state) {
        platform->state = state;
        F_h11_41F6(PLATFORM_ANIMATION, &platform->animation, state, platform->x, platform->y);
    }
    if (G_h01_8A3C) {
        F_h11_5C42(number, BY_CAMERA);
    } else if (must_be_drawn) {
        F_h11_5C42(number, OF_PLATFORM);
    } else if (G_h01_7A92 && F_h11_37A0(G_h01_7A92, &x, &y) &&
               F_h11_25F8(platform->x, platform->y - 6, x, y, platform->x + 64, platform->y + 32)) {
        F_h11_5C42(number, OF_PLATFORM);
    }
}
