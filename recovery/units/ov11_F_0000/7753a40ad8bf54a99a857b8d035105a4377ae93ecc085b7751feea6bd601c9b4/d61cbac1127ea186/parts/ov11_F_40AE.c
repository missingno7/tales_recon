extern int F_h00_57D2();
extern int F_h00_86A8();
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
extern int G_h01_A156;
extern struct Hippo G_h01_A15E[24];

F_h11_40AE(number)
int number;
{
    struct Hippo *unused;

    unused = &G_h01_A15E[number];
    G_h01_A156 = 0;
    F_h00_86A8(5L);
    F_h00_57D2(91);
}
