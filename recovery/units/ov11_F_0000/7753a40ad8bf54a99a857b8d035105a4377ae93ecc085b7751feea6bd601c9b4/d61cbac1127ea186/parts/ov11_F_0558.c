#define SPLASH 6
#define HANG 8
#define PART_WIDTH 104
extern int G_h01_8A3E;
extern int G_h01_8A4A;
extern int G_h01_8A42;
extern int G_h01_8A48;
extern int G_h01_8A44;
extern int G_h01_1300[13];
extern int G_h01_94AE;
extern int G_h01_94BE;

/* The camera follows in jumps: past 240 or before 72 pixels of the screen it scrolls to the next stop, 8
 * pixels a pass. */
F_h11_0558()
{
    if (G_h01_8A42) {
        if (G_h01_8A48 == 1) {
            G_h01_8A3E += 8;
            if (G_h01_8A3E >= G_h01_8A4A) {
                G_h01_8A3E = G_h01_8A4A;
                G_h01_8A42 = 0;
                G_h01_8A44 = 1;
            }
        } else {
            G_h01_8A3E -= 8;
            if (G_h01_8A3E <= G_h01_8A4A) {
                G_h01_8A3E = G_h01_8A4A;
                G_h01_8A42 = 0;
                G_h01_8A44 = 1;
            }
        }
    } else if (G_h01_94BE >= G_h01_8A3E + 240 && G_h01_8A3E < 856) {
        G_h01_8A42 = 1;
        G_h01_8A4A = G_h01_1300[G_h01_94BE / PART_WIDTH - 1];
        G_h01_8A48 = 1;
    } else if (G_h01_94BE < G_h01_8A3E + 72 && G_h01_94AE != HANG && G_h01_94AE != SPLASH &&
               G_h01_8A3E > 0) {
        G_h01_8A42 = 1;
        G_h01_8A4A = G_h01_1300[G_h01_94BE / PART_WIDTH - 1];
        G_h01_8A48 = 0;
    }
}
