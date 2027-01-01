#define FALL 2
#define OF_PLAYER 10
extern int G_h01_94AE;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_94B6;
extern int G_h01_94D4;

F_h11_0B4C()
{
    if (G_h01_94B4) {
        F_h11_5FB2(G_h01_94D6, &G_h01_94C0);
    } else if (G_h01_94B6) {
        if (F_h11_405A(G_h01_94D4)) {
            G_h01_94AE = FALL;
            F_h11_4B0C(FALL);
            G_h01_94B6 = 0;
        } else {
            F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
            F_h11_40E0(G_h01_94D4, OF_PLAYER);
        }
    }
}
