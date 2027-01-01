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
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];
extern long F_h00_75D8();

/* "M": the monkeys. */
F_h11_2C96(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Monkey *monkey;

    line = F_h00_75D8(text, 'M');
    F_h00_704E(line, "M %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d ", &number) < 1) {
            F_h00_3674(901);
            goto next_row;
        }
        monkey = &G_h01_9FCE[number];
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d\n",
                   &monkey->tiles[0], &monkey->tiles[1], &monkey->tiles[2], &monkey->x,
                   &monkey->y, &monkey->climbs) != 6)
            goto bad_row;
        monkey->home_x = monkey->x;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(902);
    next_row:
        ;
    }
}
