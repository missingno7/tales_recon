extern long G_h01_46E6;
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define STAND 5
#define COLUMN_WIDTH 53
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_94B4;
extern int G_h01_8B1C[41][4];
extern int G_h01_940C[40];

/* A diamond is worth 50 dollars. Without a branch, a neighbour branch in reach or a platform the player
 * falls. */
F_h11_0BB6()
{
    int tile, left, middle, bottom;

    middle = PLAYER_MIDDLE_X;
    if (PLAYER_FEET_ROW < 3) {
        if ((tile = G_h01_8B1C[G_h01_94BA][PLAYER_FEET_ROW]) != 0 && G_h01_940C[tile] != 0) {
            left = G_h01_94BA * COLUMN_WIDTH;
            bottom = (PLAYER_FEET_ROW << 5) + 48;
            if (F_h11_25D6(left + 15, middle, left + 33) &&
                F_h11_25D6(bottom - 15, G_h01_94C0 + 18, bottom)) {
                F_h00_57D2(32);
                G_h01_940C[tile] = 0;
                G_h01_46E6 += 50;
                G_h01_8A3C = 3;
            }
        }
    }

    switch (G_h01_94AE) {
    case WALK:
    case STAND:
        do {
            if (G_h01_94B4 != 0) {
                break;
            }
            if (G_h01_8B1C[G_h01_94BA][PLAYER_FEET_ROW] == 0 && G_h01_94BC < 3) {
                if (G_h01_8B1C[G_h01_94BA - 1][PLAYER_FEET_ROW] != 0 &&
                    middle + 1 < F_h11_5A12(0, G_h01_94BA - 1)) {
                    break;
                }
                if (G_h01_8B1C[G_h01_94BA + 1][PLAYER_FEET_ROW] != 0 &&
                    middle + 4 > F_h11_5A62(0, G_h01_94BA + 1)) {
                    break;
                }
                G_h01_94AE = FALL;
                F_h11_4B0C(FALL);
            }
        } while (0);
        break;
    }
}
