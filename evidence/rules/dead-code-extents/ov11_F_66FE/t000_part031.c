extern unsigned int F_h00_463E();
#define OF_HIPPO 6
#define OF_PLAYER 10
#define RISING 2
#define SINKING 3
#define HIPPO_DISTANCE 128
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
extern int G_h01_8A3E;
extern int G_h01_8A42;
extern int G_h01_8A3C;
extern int G_h01_94C0;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A150;
extern int G_h01_A154;
extern int G_h01_A15A;

/* Every second pass the river flows on and each hippo in it may rise or sink a step. */
F_h11_3D9A()
{
    int screen;
    int first;
    struct Hippo *hippo;
    int i;
    int number;

    if (G_h01_8A42)
        G_h01_A15A = 3;
    else if (G_h01_A15A <= 0)
        G_h01_A15A = 2;
    --G_h01_A15A;
    screen = G_h01_8A3E / HIPPO_DISTANCE;
    first = (G_h01_A158 + screen) % G_h01_A152;
    for (i = 0; i < 5; ++i) {
        hippo = &G_h01_A15E[(first + i) % G_h01_A152];
        number = (first + i) % G_h01_A152;
        if (G_h01_A15A == 0) {
            if (hippo->is_there && hippo->x + hippo->width > 1168) {
                if (hippo->depth < hippo->depths)
                    ++hippo->depth;
            } else if (hippo->is_there == 1 &&
                       (unsigned)(F_h00_463E() & 15) < (unsigned)hippo->restlessness) {
                if (hippo->movement == RISING) {
                    if (hippo->depth <= 0 &&
                        (unsigned)(F_h00_463E() & 15) < (unsigned)G_h01_A150)
                        hippo->movement = SINKING;
                    else if (hippo->depth > 0)
                        --hippo->depth;
                } else if (hippo->movement == SINKING) {
                    if (hippo->depth >= hippo->depths &&
                        (unsigned)(F_h00_463E() & 15) < (unsigned)G_h01_A150)
                        hippo->movement = RISING;
                    else if (hippo->depth < hippo->depths)
                        ++hippo->depth;
                }
            }
            F_h11_40E0(number, OF_HIPPO);
        }
        if ((G_h01_94C0 + 16) >> 5 >= 3)
            F_h11_40E0(number, OF_PLAYER);
        else if (G_h01_8A3C)
            F_h11_40E0(number, OF_HIPPO);
    }
    if (G_h01_A15A == 0) {
        G_h01_A154 += 4;
        if (G_h01_A154 >= HIPPO_DISTANCE) {
            G_h01_A154 = 0;
            --G_h01_A158;
            if (G_h01_A158 < 0)
                G_h01_A158 = G_h01_A152 - 1;
        }
    }
}
