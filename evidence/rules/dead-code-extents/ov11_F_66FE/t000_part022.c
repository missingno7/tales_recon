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
#define OF_MONKEY_BACKGROUND 7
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

F_h11_2E26(number, who)
int number;
int who;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    monkey->animation.draws = 2;
    if (monkey->animation.redrawn_by == 0 || who == OF_MONKEY_BACKGROUND)
        monkey->animation.redrawn_by = who;
    if (who == OF_MONKEY_BACKGROUND) {
        F_h11_4696(monkey->previous_x, monkey->previous_y, 64, 74, number + 1);
        if (monkey->tiles[0])
            F_h11_5962(monkey->tiles[0], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[1])
            F_h11_5962(monkey->tiles[1], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[2])
            F_h11_5962(monkey->tiles[2], OF_MONKEY_BACKGROUND);
    }
}
