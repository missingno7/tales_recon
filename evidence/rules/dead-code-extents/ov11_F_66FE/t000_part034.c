#define OF_HIPPO 6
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

F_h11_407C(number)
int number;
{
    G_h01_A15E[number].depth = G_h01_A15E[number].depths;
    F_h11_40E0(number, OF_HIPPO);
}

extern int F_h00_57D2();
extern int F_h00_86A8();
extern int G_h01_A156;
F_h11_40AE(number)
int number;
{
    struct Hippo *unused;

    unused = &G_h01_A15E[number];
    G_h01_A156 = 0;
    F_h00_86A8(5L);
    F_h00_57D2(91);
}

#define OF_HIPPO 6
F_h11_40E0(number, who)
int number;
int who;
{
    struct Hippo *hippo;

    hippo = &G_h01_A15E[number];
    hippo->draws = 2;
    if (hippo->redrawn_by == 0 || who == OF_HIPPO)
        hippo->redrawn_by = who;
    if (who == OF_HIPPO)
        F_h11_4696(hippo->previous_x, hippo->previous_y, 88, 30, number % 4 + 18);
}
