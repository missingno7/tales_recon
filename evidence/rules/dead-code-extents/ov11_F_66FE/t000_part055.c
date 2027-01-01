#define OF_PLAYER 10
#define COLUMN_WIDTH 53
extern int G_h01_8B1C[41][4];

/* The player is given with the size of his picture, so less counts as touched. */
F_h11_583A(x, y, width, height, who)
int x, y, width, height, who;
{
    int number, column, row, last_column, last_row;

    if (who == OF_PLAYER) {
        last_column = x + width;
        last_row = y + height;
        x = (x - 24) / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = (last_column + 24) / COLUMN_WIDTH;
        last_row = (last_row - 16) >> 5;
    } else {
        last_column = x + width;
        last_row = y + height;
        x = x / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = last_column / COLUMN_WIDTH;
        last_row = (last_row - 48) >> 5;
    }
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    for (column = x; column <= last_column; column++)
        for (row = y; row <= last_row; row++) {
            number = G_h01_8B1C[column][row];
            if (number)
                F_h11_5962(number, who);
        }
}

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
