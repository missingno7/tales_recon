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

F_h11_5962(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    tile->draws = 2;
    if (tile->redrawn_by == 0 || who == OF_TILE)
        tile->redrawn_by = who;
    if (who != OF_PLATFORM && tile->is_platform)
        F_h11_5C42(number, OF_TILE);
    if (who != OF_SNAKE && tile->snake)
        F_h11_66FE(tile->snake, OF_TILE);
}
