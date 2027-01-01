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
#define PLATFORM_AT_REST 1
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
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
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];

F_h11_5EC0(number)
int number;
{
    struct Tile *platform;

    platform = &G_h01_8BEC[number];
    platform->state = PLATFORM_AT_REST;
    G_h01_94B4 = 0;
    G_h01_94D6 = 0;
    G_h01_37F0 = 0;
    G_h01_37EE = 0;
    F_h11_5C42(number, OF_PLATFORM);
    F_h11_41F6(PLATFORM_ANIMATION, &platform->animation, PLATFORM_AT_REST, platform->x, platform->y);
}
