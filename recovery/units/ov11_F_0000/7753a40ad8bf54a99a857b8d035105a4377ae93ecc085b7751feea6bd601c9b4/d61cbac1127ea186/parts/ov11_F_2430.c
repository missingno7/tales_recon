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
#define OF_BIRD 12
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
extern struct Animation G_h01_9FAA;
extern int G_h01_9FC8;
extern int G_h01_9FCA;

F_h11_2430(who)
int who;
{
    G_h01_9FAA.draws = 2;
    if (who == OF_BIRD)
        F_h11_4696(G_h01_9FC8, G_h01_9FCA, 40, 32, 33);
    F_h11_247C(OF_BIRD, G_h01_9FC8, G_h01_9FCA, 40, 32);
}
