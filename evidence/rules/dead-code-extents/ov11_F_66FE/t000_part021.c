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
#define MONKEY_IS_AWAY 14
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

F_h11_2DBA(number)
int number;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->state != MONKEY_IS_AWAY)
        F_h11_4610(&monkey->animation);
    monkey->previous_x = monkey->drawn_x;
    monkey->previous_y = monkey->drawn_y;
    monkey->drawn_y = monkey->y;
    monkey->drawn_x = monkey->x;
}
