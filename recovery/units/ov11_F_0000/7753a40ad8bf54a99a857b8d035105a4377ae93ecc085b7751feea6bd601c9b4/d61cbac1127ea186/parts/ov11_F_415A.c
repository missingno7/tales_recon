#define SPLASH 6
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
extern int G_h01_94AE;
extern int G_h01_94C0;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern int G_h01_A156;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A15A;

/* The player flows and sinks with his hippo; without it he falls into the water. */
void F_h11_415A(number, x, y)
int number;
int *x;
int *y;
{
    struct Hippo *hippo;
    int hippo_y;

    hippo = &G_h01_A15E[number];
    if (hippo->depth >= hippo->depths || F_h11_3F90(*x) < 0) {
        G_h01_94B6 = 0;
        G_h01_94D4 = 0;
        G_h01_94AE = SPLASH;
        F_h11_4B0C(SPLASH);
    } else if (G_h01_A15A == 0) {
        *x += 4;
        hippo_y = hippo->depth * 2 + hippo->y - 26;
        if (G_h01_A156 == 0)
            G_h01_A156 = G_h01_94C0;
        *y += hippo_y - G_h01_A156;
        G_h01_A156 = hippo_y;
    }
}
