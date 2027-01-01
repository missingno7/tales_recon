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
extern long F_h00_75D8();

/* "S": the snakes. */
F_h11_67B0(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Snake *snake;

    line = F_h00_75D8(text, 'S');
    F_h00_704E(line, "S %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, " %d ", &number) < 1) {
            F_h00_3674(521);
            goto next_row;
        }
        snake = &G_h01_A464[number];
        if (F_h00_704E(line, "%*d %d %d %d %d\n",
                   &snake->column, &snake->row, &snake->x, &snake->y) != 4)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(523);
    next_row:
        ;
    }
}
