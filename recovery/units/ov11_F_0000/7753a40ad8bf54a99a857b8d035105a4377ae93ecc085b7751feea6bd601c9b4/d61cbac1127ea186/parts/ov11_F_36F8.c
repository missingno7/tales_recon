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
extern int G_h01_8A3E;
extern struct Monkey G_h01_9FCE[6];
extern struct Sprite *G_h01_9F6E;

F_h11_36F8(number)
int number;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies) {
        G_h01_9F6E->x = monkey->coconut_x - G_h01_8A3E;
        G_h01_9F6E->y = monkey->coconut_y;
        G_h01_9F6E->frame = 0;
        if (G_h01_9F6E->x > 0)
            if (G_h01_9F6E->y < 154)
                F_h00_34E0(G_h01_9F6E);
        monkey->coconut_previous_x = monkey->coconut_drawn_x;
        monkey->coconut_previous_y = monkey->coconut_drawn_y;
        monkey->coconut_drawn_x = G_h01_9F6E->x + G_h01_8A3E;
        monkey->coconut_drawn_y = G_h01_9F6E->y;
    }
}
