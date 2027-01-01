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
