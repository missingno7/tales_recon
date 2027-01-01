#define HIPPO_DISTANCE 128
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Hippo {
    int unused;
    int y;
    int is_there, kind;
    int width, height;
    int depth, depths;
    int movement;
    int restlessness;
    int x, previous_x, drawn_y, previous_y;
    int draws, redrawn_by;
};
extern int G_h01_94B0;
extern int G_h01_94BE;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A154;

/* The number of the hippo that carries somebody at x, or -1. */
int F_h11_3F90(x)
int x;
{
    struct Hippo *hippo;
    int screen;
    int number;
    int hippo_x;
    int result;

    result = -1;
    screen = x / HIPPO_DISTANCE + 1;
    if (x % HIPPO_DISTANCE < G_h01_A154)
        --screen;
    hippo_x = (screen - 1) * HIPPO_DISTANCE + G_h01_A154;
    number = (G_h01_A158 + screen) % G_h01_A152;
    hippo = &G_h01_A15E[number];
    if (hippo->is_there == 1 && hippo->depth < hippo->depths)
        if (F_h11_25D6(hippo->depth + hippo_x + 10, PLAYER_MIDDLE_X, hippo->width + hippo_x))
            result = number;
    return result;
}
