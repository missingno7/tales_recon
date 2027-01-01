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
extern int F_h00_34E0();
#define OF_TILE 2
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
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_940C[40];
extern int G_h01_37F2;
extern struct Sprite *G_h01_9F5E;
extern struct Sprite *G_h01_9FA2;

/* The leaves of the branches on the screen that something touched, then the diamonds on them. */
F_h11_55B8()
{
    int column, row, first, number, x, y;
    struct Tile *tile;

    if (G_h01_37F2) {
        G_h01_37F2 = 0;
        for (column = 0; column < 24; column++) {
            x = column * COLUMN_WIDTH + (!((column & 1) ^ 1) ? -4 : -24);
            for (row = 2; row >= 0; row--) {
                number = G_h01_8B1C[column][row];
                if (number) {
                    tile = &G_h01_8BEC[(long)number];
                    if (!tile->is_platform) {
                        y = row * 32 + 48;
                        tile->x = x;
                        tile->y = y;
                    }
                }
            }
        }
    }
    first = (G_h01_8A3E - 12) / COLUMN_WIDTH;
    first = (first < 0) ? 0 : first;
    for (column = 6; column >= 0; column--) {
        for (row = 2; row >= 0; row--) {
            number = G_h01_8B1C[first + column][row];
            if (number) {
                tile = &G_h01_8BEC[(long)number];
                if (G_h01_8A3C)
                    F_h11_5962(number, OF_TILE);
                if (tile->draws > 0 && !tile->is_platform) {
                    G_h01_9F5E->x = tile->x - G_h01_8A3E;
                    G_h01_9F5E->y = tile->y;
                    G_h01_9F5E->frame = (char)tile->frame;
                    F_h00_34E0(G_h01_9F5E);
                    tile->draws--;
                    if (!tile->draws)
                        tile->redrawn_by = 0;
                }
            }
        }
    }
    for (column = 6; column >= 0; column--) {
        x = (column + first) * COLUMN_WIDTH - G_h01_8A3E;
        for (row = 2; row >= 0; row--) {
            number = G_h01_8B1C[first + column][row];
            if (number) {
                tile = &G_h01_8BEC[(long)number];
                if (tile->draws > 0) {
                    y = row * 32 + 48;
                    if (G_h01_940C[number] > 0 && !tile->snake) {
                        G_h01_9FA2->x = x + 16;
                        G_h01_9FA2->y = y - 13;
                        F_h00_34E0(G_h01_9FA2);
                    }
                }
            }
        }
    }
}
