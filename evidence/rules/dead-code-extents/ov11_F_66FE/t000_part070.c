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
extern char G_h01_46E0;
extern unsigned int F_h00_463E();
#define PLATFORM_AT_REST 1
#define OF_TILE 2
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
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
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];
extern int G_h01_940C[40];
extern int G_h01_37EC;
extern int G_h01_37F2;

/* One branch in four gets a diamond. The difficulty chooses a number here that nothing uses. */
F_h11_62B4(is_first)
int is_first;
{
    int i, unused, unused_too;

    G_h01_37F2 = 1;
    switch (G_h01_46E0) {
    case 0:
        unused = 35;
        break;
    case 1:
        unused = 25;
        break;
    case 2:
        unused = 15;
        break;
    }
    for (i = 1; i < G_h01_37EC; i++) {
        F_h11_5962(i, OF_TILE);
        if (G_h01_8BEC[i].is_platform != 0) {
            G_h01_8BEC[i].state = PLATFORM_AT_REST;
            G_h01_8BEC[i].x = G_h01_8BEC[i].column * COLUMN_WIDTH + ((((G_h01_8BEC[i].column & 1) ^ 1) == 0) ? 4 : -8) - 1;
            G_h01_8BEC[i].y = G_h01_8BEC[i].row * 32 + 48;
            F_h11_5C42(i, OF_PLATFORM);
            F_h11_41F6(PLATFORM_ANIMATION, &G_h01_8BEC[i].animation, PLATFORM_AT_REST, G_h01_8BEC[i].x, G_h01_8BEC[i].y);
        } else if (is_first && F_h00_463E() % 100 < 25)
            G_h01_940C[i] = 1;
    }
    G_h01_37F0 = 0;
    G_h01_37EE = 0;
    if (is_first) {
        unused_too = F_h11_5A62(1, 0);
        unused_too = F_h11_5A12(1, 0);
    }
}
