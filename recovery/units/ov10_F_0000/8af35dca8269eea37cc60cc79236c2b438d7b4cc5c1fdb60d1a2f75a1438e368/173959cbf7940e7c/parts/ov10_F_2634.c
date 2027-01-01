struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_30F0();
extern int F_h00_34E0();
extern unsigned int F_h00_463E();
extern int F_h00_8A46();
#define PARTY_WALKS_RIGHT 10
#define PARTY_WALKS_FRONT 11
#define PARTY_WALKS_LEFT 13
#define PARTY_STANDS 17
#define LOOKS_BACK 5
#define SLIPS 6
#define FIRST_LIGHT_COLOUR ((short *)(G_h01_5392 + 54))[0]
#define SECOND_LIGHT_COLOUR ((short *)(G_h01_5392 + 60))[0]
extern int G_h01_4356[64];
extern int G_h01_79B2;
extern char G_h01_79A6;
extern char G_h01_79A4;
extern int G_h01_79AE;
extern int G_h01_79B0;
extern char G_h01_79A2;
extern char G_h01_79A3;
extern char *G_h01_5392;
extern long G_h01_7998;
extern short G_h01_060A[12];
extern short G_h01_0626[8];
extern short G_h01_0636[8];
extern short G_h01_0646[8];
extern short G_h01_0656[8];
extern struct Sprite G_h01_726C;
extern struct Sprite G_h01_72A2;
extern struct Sprite G_h01_72D8;
extern struct Sprite G_h01_741C;
extern struct Sprite G_h01_7452;
extern struct Sprite G_h01_74F4;
extern int F_h00_8A68();

/* Draws the party with the light of the torch around it and the torch in its hand. The flicker is two colours
 * of the palette and one of four pictures. */
void F_h10_2634(party, picture, frame)
struct Sprite *party;
int picture, frame;
{
    short *torch_places;
    int direction, x, y, width, height;

    if (picture == PARTY_STANDS) {
        party->x = 82;
        party->y = 38;
        if (G_h01_79A6 == 2) {
            party->x = 83;
            party->y = 47;
        }
        if (frame == SLIPS) {
            party->x = 85;
            party->y = 48;
        }
        torch_places = G_h01_060A;
        x = party->x - 30;
        y = party->y - 30;
        width = 180;
        height = 160;
    } else if (picture == PARTY_WALKS_RIGHT) {
        torch_places = G_h01_0626;
        x = party->x - 32;
        y = party->y - 38;
        width = 180;
        height = 158;
    } else if (picture == PARTY_WALKS_FRONT) {
        torch_places = G_h01_0636;
        x = party->x;
        y = party->y - 38;
        width = 180;
        height = 180;
    } else if (picture == PARTY_WALKS_LEFT) {
        torch_places = G_h01_0656;
        x = party->x;
        y = party->y - 40;
        width = 180;
        height = 170;
    } else {
        torch_places = G_h01_0646;
        x = party->x - 40;
        y = party->y - 18;
        width = 190;
        height = 158;
    }

    if (x < 0)
        x = 0;
    else if (x > 320)
        x = 320;
    if (y < 0)
        y = 0;
    else if (y > 200)
        y = 200;

    DRAW_BACKGROUND();

    direction = frame;
    F_h00_8A68(G_h01_7998, 0L, 0L, G_h01_46CA,
                      (long)(torch_places[direction * 2] + party->x - 72),
                      (long)(torch_places[direction * 2 + 1] + party->y - 64), 144L, 135L, 238L);

    if (G_h01_79B2 == 0) {
        switch (G_h01_79A2) {
        case 0:
            FIRST_LIGHT_COLOUR = 0x832;
            SECOND_LIGHT_COLOUR = 0xb20;
            break;
        case 1:
            FIRST_LIGHT_COLOUR = 0x842;
            SECOND_LIGHT_COLOUR = 0xb30;
            break;
        case 2:
            FIRST_LIGHT_COLOUR = 0x943;
            SECOND_LIGHT_COLOUR = 0xa30;
            break;
        case 3:
            FIRST_LIGHT_COLOUR = 0x843;
            SECOND_LIGHT_COLOUR = 0xa20;
            break;
        }
        F_h00_30F0();
    }

    if ((picture == PARTY_STANDS && direction != LOOKS_BACK && direction != SLIPS) ||
        picture == PARTY_WALKS_FRONT)
        F_h00_34E0(party);

    if (G_h01_79A4 < (G_h01_79AE >> 1)) {
        G_h01_726C.frame = G_h01_79A2;
        G_h01_726C.x = torch_places[direction * 2] + party->x - 15;
        G_h01_726C.y = torch_places[direction * 2 + 1] + party->y - 64;
        if (G_h01_79A6 == 2) {
            G_h01_726C.x = torch_places[direction * 2] + 67;
            G_h01_726C.y = torch_places[direction * 2 + 1] - 26;
        }
        F_h00_34E0(&G_h01_726C);
    } else if (G_h01_79A4 < G_h01_79AE - G_h01_79B0) {
        G_h01_72A2.frame = G_h01_79A2;
        G_h01_72A2.x = torch_places[direction * 2] + party->x - 11;
        G_h01_72A2.y = torch_places[direction * 2 + 1] + party->y - 51;
        if (G_h01_79A6 == 2) {
            G_h01_72A2.x = torch_places[direction * 2] + 71;
            G_h01_72A2.y = torch_places[direction * 2 + 1] - 13;
        }
        F_h00_34E0(&G_h01_72A2);
    } else {
        G_h01_72D8.frame = G_h01_79A2;
        G_h01_72D8.x = torch_places[direction * 2] + party->x - 6;
        G_h01_72D8.y = torch_places[direction * 2 + 1] + party->y - 42;
        if (G_h01_79A6 == 2) {
            G_h01_72D8.x = torch_places[direction * 2] + 76;
            G_h01_72D8.y = torch_places[direction * 2 + 1] - 4;
        }
        F_h00_34E0(&G_h01_72D8);
    }

    if (picture != PARTY_WALKS_FRONT &&
        (picture != PARTY_STANDS ||
         (picture == PARTY_STANDS && (direction == LOOKS_BACK || direction == SLIPS))))
        F_h00_34E0(party);
    F_h00_34E0(&G_h01_74F4);
    F_h00_34E0(&G_h01_7452);
    F_h00_34E0(&G_h01_741C);

    if (picture == PARTY_STANDS && G_h01_79A6 == 0)
        F_h10_22E6(G_h01_4356);

    G_h01_79A2 = F_h00_463E() & 3;
    if (G_h01_79A3 == G_h01_79A2) {
        G_h01_79A2++;
        if (G_h01_79A2 > 3)
            G_h01_79A2 = 0;
    }
    G_h01_79A3 = G_h01_79A2;
}
