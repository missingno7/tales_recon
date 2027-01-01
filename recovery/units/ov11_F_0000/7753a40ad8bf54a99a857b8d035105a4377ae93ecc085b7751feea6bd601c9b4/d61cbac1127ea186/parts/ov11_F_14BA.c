extern int F_h00_30F0();
#define STAND 5
#define COLUMN_WIDTH 53
extern int G_h01_94AC;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_94C2;
extern int G_h01_94C4;
extern int G_h01_94C6;
extern int G_h01_94C8;
extern int G_h01_94B2;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern int G_h01_94D8;
extern int G_h01_1708[4];

/* Each attempt is another nephew: the four colours of his clothes change. He starts on the first
 * branch. */
F_h11_14BA(is_first)
int is_first;
{
    int attempts_left;

    if (is_first)
        G_h01_94AC = 1;
    else
        G_h01_94AC++;
    attempts_left = 3 - G_h01_94AC + 1;
    switch (attempts_left) {
    case 3:
        G_h01_1708[0] = 0x062;
        G_h01_1708[1] = 0x082;
        G_h01_1708[2] = 0x0b3;
        G_h01_1708[3] = 0x4d8;
        break;
    case 2:
        G_h01_1708[0] = 0x005;
        G_h01_1708[1] = 0x008;
        G_h01_1708[2] = 0x11c;
        G_h01_1708[3] = 0x44d;
        break;
    case 1:
        G_h01_1708[0] = 0x500;
        G_h01_1708[1] = 0x800;
        G_h01_1708[2] = 0xc00;
        G_h01_1708[3] = 0xd44;
        break;
    }
    F_h00_30F0(0);
    G_h01_94AE = STAND;
    G_h01_94B0 = 1;
    G_h01_94B2 = 0;
    G_h01_94B6 = 0;
    G_h01_94B4 = 0;
    G_h01_94D4 = 0;
    G_h01_94D6 = 0;
    G_h01_94D8 = 0;
    F_h11_5BC4(&G_h01_94BA, &G_h01_94BC);
    G_h01_94BE = G_h01_94BA * COLUMN_WIDTH + 8;
    G_h01_94C0 = (G_h01_94BC << 5) + 16;
    G_h01_94C2 = G_h01_94C6 = G_h01_94BE - (G_h01_94B0 ? 16 : 0);
    G_h01_94C8 = G_h01_94C0;
    G_h01_94C4 = G_h01_94C0;
    F_h11_4B0C(G_h01_94AE);
}
