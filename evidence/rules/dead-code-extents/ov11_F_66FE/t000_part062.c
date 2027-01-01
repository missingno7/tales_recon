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
#define OF_TILE 2
#define OF_PLATFORM 3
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
extern struct Tile G_h01_8BEC[40];

F_h11_5C42(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    tile->animation.draws = 2;
    if (tile->animation.redrawn_by == 0 || who == OF_PLATFORM)
        tile->animation.redrawn_by = who;
    if (who == OF_PLATFORM) {
        F_h11_4696(tile->x, tile->y - 6, 72, 32, 24);
        if (tile->neighbour)
            F_h11_5962(tile->neighbour, OF_TILE);
        if (tile->other_neighbour)
            F_h11_5962(tile->other_neighbour, OF_TILE);
    }
}
