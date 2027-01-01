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
#define FALL 2
#define MONKEY_LAUGHS 18
#define OF_MONKEY 2
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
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
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern struct Monkey G_h01_9FCE[6];

F_h11_37E4(number)
int number;
{
    int x;
    int y;
    struct Monkey *monkey;
    int is_hit;

    x = PLAYER_MIDDLE_X;
    y = G_h01_94C0 + 16;
    monkey = &G_h01_9FCE[number];
    is_hit = 0;
    if (monkey->coconut_flies != 0) {
        is_hit = F_h11_262E(x - 4, y - 6, x + 4, y + 6,
                                      monkey->coconut_x + 4, monkey->coconut_y + 2,
                                      monkey->coconut_x + 8, monkey->coconut_y + 12);
    }
    if (is_hit != 0) {
        if (monkey->coconut_falls == 0) {
            monkey->state = MONKEY_LAUGHS;
            F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_LAUGHS, monkey->x, monkey->y);
        } else if (G_h01_94B6 != 0) {
            F_h11_407C(G_h01_94D4);
            G_h01_94B6 = 0;
        }
        G_h01_94AE = FALL;
        F_h11_4B0C(FALL);
        monkey->coconut_flies = 0;
        F_h11_4696(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    }
    return is_hit;
}
