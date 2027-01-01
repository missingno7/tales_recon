#define OF_TREASURE 9
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern int G_h01_12FE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern struct Goal G_h01_A6A8[3];

F_h11_70DC(number)
int number;
{
    struct Goal *treasure;

    treasure = &G_h01_A6A8[number];
    if (F_h11_25D6(treasure->column - 2, G_h01_94BA, treasure->column + 1)) {
        F_h11_717A(number, OF_TREASURE);
        if (F_h11_25F8(treasure->x, treasure->y, PLAYER_MIDDLE_X, G_h01_94C0 + 16,
                                   treasure->x + 48, treasure->y + 30))
            G_h01_12FE = 1;
    }
}

F_h11_717A(number)
int number;
{
    G_h01_A6A8[number].draws = 2;
}
