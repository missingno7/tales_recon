#define NO_SOUND 0
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_46D6;
extern long G_h01_2C26;
extern char G_h01_2C2C;
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_435E();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern int F_h00_868C();
#define LOST 7
#define BITTEN 45
#define PART_WIDTH 104
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern int G_h01_7A94;
extern int G_h01_12FE;
extern int G_h01_94AC;
extern int G_h01_8A3E;
extern int G_h01_8A42;
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94E6;
extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_94B8;
extern struct ScreenPart G_h01_8A66[13];
extern int G_h01_8B1C[41][4];
extern int G_h01_940C[40];
extern char G_h01_16E6[1];
extern long G_h01_9FA6;

/* Plays one level. Returns 1 when the nephews reached the treasure, and 0 after three lost attempts. */
recovered(level)
int level;
{
    int i;
    int unused;
    int first;
    int end;
    struct ScreenPart *part;
    int is_dark;
    char unused_too[200];

    is_dark = 1;
    G_h01_7A94 = level;
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h11_15C8(1);
    F_h11_2A3A();
    F_h11_4EC6();
    F_h11_69A4();
    F_h11_3A24();
    F_h11_21F8();
    F_h11_68B0();
    F_h11_6FFE();
    F_h11_14BA(1);
    G_h01_2C26 = 0;
    G_h01_2C2C = 0;
    F_h00_330E();
    G_h01_12FE = 0;
    F_h00_8BC8(G_h01_46CA, 0L);
    DRAW_BACKGROUND();
    F_h11_62B4(1);
    F_h00_4EC6();
    F_h00_0FDE(2);
    F_h00_4D04(8);
    F_h00_57D2(92);
    G_h01_940C[G_h01_8B1C[G_h01_94BA][G_h01_94BC]] = 0;
    G_h01_94B8 = 0;
    F_h00_435E();
    while (G_h01_12FE == 0) {
        if (G_h01_8A3C == 0) {
            F_h11_13DC();
        }
        G_h01_94E6 = 0;
        F_h11_063A();
        F_h11_0BB6();
        if (G_h01_12FE != 0)
            continue;
        if (G_h01_94AE == LOST) {
            F_h00_57D2(NO_SOUND);
            F_h00_86A8(50L);
            F_h00_330E();
            if (G_h01_94AC < 3) {
                G_h01_8A3C = 3;
                is_dark = 1;
                F_h11_49CE();
                F_h11_15C8(0);
                F_h11_14BA(0);
                F_h11_2A3A();
                F_h11_62B4(0);
                F_h11_3A24();
                F_h11_21F8();
                F_h00_86A8(100L);
                G_h01_94B8 = 0;
                F_h00_57D2(92);
            } else {
                break;
            }
        }
        F_h11_0558();
        if (G_h01_8A42) {
            G_h01_8A3C = 3;
        }

        /* Everything in the three or four parts on the screen moves, then is drawn. */
        first = G_h01_8A3E / PART_WIDTH;
        end = (G_h01_8A42 ? 4 : 3) + first;
        for (i = first; i < end; i++) {
            part = &G_h01_8A66[i];
            if (part->platform) {
                F_h11_5D14(part->platform);
            }
            if (part->twig) {
                F_h11_51C0(part->twig);
            }
            if (part->vine) {
                F_h11_6CFE(part->vine);
                if (part->second_vine) {
                    F_h11_6CFE(part->second_vine);
                }
            }
            if (part->monkey) {
                F_h11_2EEA(part->monkey);
            }
            if (part->monkey) {
                F_h11_3532(part->monkey);
            }
            if (part->snake) {
                F_h11_6486(part->snake);
                F_h11_6582(part->snake);
            }
            if (part->treasure) {
                F_h11_70DC(part->treasure);
            }
        }
        F_h11_3D9A();
        F_h11_2272();
        F_h11_0B4C();
        F_h11_0D8E();
        if (G_h01_8A3C > 1) {
            F_h11_4848();
        }
        if (G_h01_8A3C > 0) {
            F_h11_487E(G_h01_8A3E, 0, 320, G_h01_8A3C == 1);
            G_h01_8A3C--;
        } else {
            F_h11_4790();
        }
        for (i = first; i < end; i++) {
            part = &G_h01_8A66[i];
            if (part->platform) {
                F_h11_5C1A(part->platform);
            }
            if (part->monkey) {
                F_h11_2DBA(part->monkey);
            }
        }
        F_h11_3B92();
        for (i = first; i < end; i++) {
            part = &G_h01_8A66[i];
            if (part->twig) {
                F_h11_519C(part->twig);
            }
            if (part->monkey) {
                F_h11_36F8(part->monkey);
                F_h11_37E4(part->monkey);
            }
            if (part->vine) {
                F_h11_6C3A(part->vine);
                if (part->second_vine) {
                    F_h11_6C3A(part->second_vine);
                }
            }
            if (part->snake && G_h01_94AE == BITTEN) {
                F_h11_645E(part->snake);
            }
            if (part->treasure) {
                F_h11_706C(part->treasure);
            }
        }
        F_h11_1372();
        F_h11_23F4();
        F_h11_27CC();
        if (is_dark) {
            F_h00_330E();
            F_h00_307C();
            G_h01_46D6 = G_h01_16E6;
            F_h00_31AA(G_h01_16E6);
            is_dark = 0;
            F_h00_435E();
        } else {
            F_h00_307C();
        }
    }
    F_h11_049C();
    F_h11_4A92();
    F_h00_330E();
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = G_h01_9FA6;
    F_h00_2816(G_h01_46DA);
    F_h00_57D2(NO_SOUND);
    F_h00_4EC6();
    return G_h01_12FE;
}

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
extern int F_h00_3BD2();
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;
extern struct Sprite *G_h01_9F5E;
extern struct Sprite *G_h01_9F62;
extern struct Sprite *G_h01_9FA2;
extern struct Sprite *G_h01_9F6A;
extern struct Sprite *G_h01_9F6E;
extern struct Sprite *G_h01_9F82;
extern struct Sprite *G_h01_9F7E;
extern struct Sprite *G_h01_9F9E;
extern struct Sprite *G_h01_9F66;
extern struct Sprite *G_h01_9F8A;
extern struct Sprite *G_h01_9F76;
extern struct Sprite *G_h01_9F92;
extern struct Sprite *G_h01_9F96;
extern struct Sprite *G_h01_9F9A;

F_h11_049C()
{
    F_h00_3BD2(G_h01_9F8E);
    F_h00_3BD2(G_h01_9F4E);
    F_h00_3BD2(G_h01_9F52);
    F_h00_3BD2(G_h01_9F56);
    F_h00_3BD2(G_h01_9F5E);
    F_h00_3BD2(G_h01_9F62);
    F_h00_3BD2(G_h01_9F66);
    F_h00_3BD2(G_h01_9F6A);
    F_h00_3BD2(G_h01_9F82);
    F_h00_3BD2(G_h01_9F7E);
    F_h00_3BD2(G_h01_9F6E);
    F_h00_3BD2(G_h01_9F76);
    F_h00_3BD2(G_h01_9F8A);
    F_h00_3BD2(G_h01_9F92);
    F_h00_3BD2(G_h01_9F96);
    F_h00_3BD2(G_h01_9F9A);
    F_h00_3BD2(G_h01_9F9E);
    F_h00_3BD2(G_h01_9FA2);
}
