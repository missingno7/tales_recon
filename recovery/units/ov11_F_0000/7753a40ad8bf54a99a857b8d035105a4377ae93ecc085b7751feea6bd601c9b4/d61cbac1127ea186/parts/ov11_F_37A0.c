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

/* Returns 0 when the monkey has no coconut in the air. */
F_h11_37A0(number, x, y)
int number, *x, *y;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies) {
        *x = monkey->coconut_x;
        *y = monkey->coconut_y;
    }
    return monkey->coconut_flies;
}
