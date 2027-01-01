extern char G_h01_46E0;
extern unsigned int F_h00_463E();
extern int F_h00_3674();
#define OF_HIPPO 6
#define HIPPO 18
#define WATER_RING 17
#define RISING 2
#define SINKING 3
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
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A150;
extern int G_h01_A15A;

/* Everything in the river starts at rest or on the way up, by chance. */
F_h11_3A24()
{
    int i;
    struct Hippo *hippo;

    for (i = 0; i < G_h01_A152; ++i) {
        hippo = &G_h01_A15E[i];
        switch (hippo->kind) {
        case HIPPO:
            hippo->depths = 4;
            hippo->height = 32;
            hippo->width = 80;
            break;
        case WATER_RING:
            hippo->depths = 3;
            hippo->height == 20;    /* The original compares here, it does not set the height. */
            hippo->width = 80;
            break;
        default:
            F_h00_3674(4555);
            break;
        }
        hippo->y = 154 - hippo->height / 4 - 1;
        hippo->drawn_y = hippo->y;
        hippo->previous_y = hippo->drawn_y;
        if ((unsigned)F_h00_463E() % 10 < 5) {
            hippo->depth = 0;
            hippo->movement = SINKING;
        } else {
            hippo->depth = hippo->depths - 1;
            hippo->movement = RISING;
        }
        F_h11_40E0(i, OF_HIPPO);
    }
    G_h01_A15A = 2;
    G_h01_A158 = (unsigned)F_h00_463E() % G_h01_A152;
    switch (G_h01_46E0) {
    case 0:
        G_h01_A150 = 1;
        break;
    case 1:
        G_h01_A150 = 2;
        break;
    case 2:
        G_h01_A150 = 3;
        break;
    }
}
