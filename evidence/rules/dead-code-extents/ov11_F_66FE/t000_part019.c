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
extern char G_h01_46E0;
#define MONKEY_IS_AWAY 14
#define OF_MONKEY 2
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
extern int G_h01_34E8;
extern int G_h01_131A[3];
extern struct Sprite *G_h01_9F6A;
extern struct Step G_h01_9D2C[2];
extern struct Step G_h01_9D4C[2];
extern struct Step G_h01_9D6C[3];
extern struct Step G_h01_9D9C[12];
extern struct Step G_h01_9E5C[5];

/* The later steps of a throw and of a laugh have other durations; the first ones keep what the memory held. */
F_h11_2A3A()
{
    int i;
    struct Monkey *monkey;

    for (i = 0; i < 2; i++) {
        G_h01_9D4C[i].sprite = G_h01_9F6A;
        G_h01_9D2C[i].sprite = G_h01_9F6A;
    }
    G_h01_9D4C[0].frame = 0;
    G_h01_9D4C[0].y = 0;
    G_h01_9D4C[1].frame = 1;
    G_h01_9D4C[1].y = 12;
    G_h01_9D2C[0].frame = 0;
    G_h01_9D2C[1].frame = 1;
    G_h01_9D2C[1].y = 12;
    for (i = 0; i < 3; i++)
        G_h01_9D6C[i].sprite = G_h01_9F6A;
    G_h01_9D6C[0].frame = 2;
    G_h01_9D6C[0].duration = 5;
    G_h01_9D6C[1].frame = 3;
    G_h01_9D6C[1].duration = 128;
    G_h01_9D6C[2].frame = 1;
    for (i = 0; i < 12; i++)
        G_h01_9D9C[i].sprite = G_h01_9F6A;
    G_h01_9D9C[0].frame = 4;
    G_h01_9D9C[1].frame = 5;
    G_h01_9D9C[1].duration = 2;
    G_h01_9D9C[2].frame = 4;
    G_h01_9D9C[3].frame = 5;
    G_h01_9D9C[3].duration = 2;
    G_h01_9D9C[4].frame = 4;
    G_h01_9D9C[5].frame = 5;
    G_h01_9D9C[5].duration = 2;
    G_h01_9D9C[6].frame = 4;
    G_h01_9D9C[7].frame = 5;
    G_h01_9D9C[7].duration = 2;
    G_h01_9D9C[8].frame = 4;
    G_h01_9D9C[9].frame = 5;
    G_h01_9D9C[9].duration = 2;
    G_h01_9D9C[10].frame = 4;
    G_h01_9D9C[11].frame = 5;
    G_h01_9D9C[11].duration = 2;
    for (i = 0; i < 5; i++)
        G_h01_9E5C[i].sprite = G_h01_9F6A;
    G_h01_9E5C[0].frame = 6;
    G_h01_9E5C[0].duration = 3;
    G_h01_9E5C[1].frame = 7;
    G_h01_9E5C[1].duration = 0;
    G_h01_9E5C[2].frame = 7;
    G_h01_9E5C[2].duration = 0;
    G_h01_9E5C[3].frame = 7;
    G_h01_9E5C[3].duration = 64;
    G_h01_9E5C[4].frame = 6;
    G_h01_9E5C[4].duration = 3;
    switch (G_h01_46E0) {
    case 0:
        G_h01_34E8 = 6;
        break;
    case 1:
        G_h01_131A[0] = 50;
        G_h01_131A[1] = 75;
        G_h01_131A[2] = 75;
        G_h01_34E8 = 3;
        break;
    case 2:
        G_h01_131A[0] = 75;
        G_h01_131A[1] = 75;
        G_h01_131A[2] = 85;
        G_h01_34E8 = 2;
        break;
    }
    for (i = 0; i < 6; i++) {
        monkey = &G_h01_9FCE[i];
        monkey->x = monkey->home_x;
        monkey->state = MONKEY_IS_AWAY;
        monkey->coconut_flies = 0;
        monkey->countdown = G_h01_34E8;
        F_h11_2E26(i, OF_MONKEY_BACKGROUND);
        F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_IS_AWAY, monkey->x, monkey->y);
    }
}
