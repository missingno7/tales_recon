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
extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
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
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_37EC;
extern long F_h00_75D8();

/* "A": the map, four rows by column. "B": the branches it names. */
F_h11_6080(text)
char *text;
{
    char *line;
    int rows;
    struct Tile *tile;
    int i;

    line = F_h00_75D8(text, 'A');
    if (F_h00_704E(line, "A %d", &rows) < 1)
        F_h00_3674(231);
    NEXT_LINE(line);
    for (i = 0; i < rows; ++i) {
        if (F_h00_704E(line, "%*d %d %d %d %d\n",
                   &G_h01_8B1C[i][0], &G_h01_8B1C[i][1], &G_h01_8B1C[i][2], &G_h01_8B1C[i][3]) == 4)
            NEXT_LINE(line);
        else
            F_h00_3674(241);
    }
    line = F_h00_75D8(text, 'B');
    if (F_h00_704E(line, "B %d", &rows) < 1)
        F_h00_3674(88);
    G_h01_37EC = rows;
    if (G_h01_37EC > 40)
        F_h00_3674(89);
    NEXT_LINE(line);
    for (i = 0, tile = G_h01_8BEC; i < rows; ++i, ++tile) {
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d %d %d %d %d\n",
                   &tile->column, &tile->row, &tile->x, &tile->y,
                   &tile->purpose_unknown, &tile->frame, &tile->is_platform, &tile->snake,
                   &tile->purpose_unknown_too, &tile->neighbour, &tile->other_neighbour) == 11)
            NEXT_LINE(line);
        else
            F_h00_3674(89);
    }
}
