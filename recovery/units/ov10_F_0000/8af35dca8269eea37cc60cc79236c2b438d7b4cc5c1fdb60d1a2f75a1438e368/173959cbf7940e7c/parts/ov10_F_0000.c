#define UP 1
#define UP_RIGHT 2
#define RIGHT 3
#define DOWN_RIGHT 4
#define DOWN 5
#define DOWN_LEFT 6
#define LEFT 7
#define UP_LEFT 8
#define FIRE 0x80
#define NO_SOUND 0
#define BUTTON_SOUND 36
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
#define KEEP_SCREEN_AS_BACKGROUND() \
    F_h00_8A46(G_h01_46D2, 0L, 0L, G_h01_46CE, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
#define WAIT_FOR_SOUND() while (G_h01_2A16 != 0)
extern char G_h01_46E0;
extern long G_h01_46E6;
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_46D6;
extern long G_h01_2C26;
extern char G_h01_2C2C;
extern char G_h01_5E5E;
extern long G_h01_46DA;
extern long G_h01_2A16;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern long F_h00_0976();
extern int F_h00_3C0E();
extern int F_h00_3AE4();
extern int F_h00_3B84();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern unsigned int F_h00_463E();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern long F_h00_86DC();
extern int F_h00_868C();
extern int F_h00_704E();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
#define VISITED 0x10
#define FINISH 0x20
#define SLIME_PIT 0x40
#define CELLS 64
#define ROW 8
#define TORCH_IS_OUT -1
#define FELL_INTO_SLIME -2
#define CAUGHT_BY_MUMMY -3
#define PARTY_WALKS_RIGHT 10
#define PARTY_WALKS_FRONT 11
#define PARTY_WALKS_BACK 12
#define PARTY_WALKS_LEFT 13
#define PARTY_STANDS 17
#define AHEAD 0
#define LOOKS_LEFT 2
#define LOOKS_FRONT 3
#define LOOKS_RIGHT 4
#define LOOKS_BACK 5
#define SLIPS 6
#define LONG_TORCH 14
#define HALF_TORCH 15
#define SHORT_TORCH 16
extern int G_h01_4356[64];
extern unsigned int G_h01_799E;
extern unsigned int G_h01_79A0;
extern unsigned int G_h01_79A8;
extern unsigned int G_h01_799C;
extern int G_h01_79B2;
extern char G_h01_79A6;
extern char G_h01_79A4;
extern char G_h01_79A5;
extern int G_h01_79AE;
extern int G_h01_79B0;
extern int G_h01_79AC;
extern char G_h01_79A2;
extern char G_h01_79AA;
extern char G_h01_79B4;
extern char G_h01_16A6[1];
extern char G_h01_1726[1];
extern long G_h01_7998;
extern short G_h01_0476[26];
extern short G_h01_04AA[24];
extern short G_h01_04DA[24];
extern short G_h01_050A[26];
extern short G_h01_053E[26];
extern short G_h01_0572[20];
extern short G_h01_059A[30];
extern short G_h01_05D6[26];
extern struct Sprite G_h01_730E;
extern struct Sprite G_h01_7236;
extern struct Sprite G_h01_78C0;
extern struct Sprite G_h01_7344;
extern struct Sprite G_h01_737A;
extern struct Sprite G_h01_73B0;
extern struct Sprite G_h01_73E6;
extern struct Sprite G_h01_726C;
extern struct Sprite G_h01_72A2;
extern struct Sprite G_h01_72D8;
extern struct Sprite G_h01_777C;
extern struct Sprite G_h01_77B2;
extern struct Sprite G_h01_77E8;
extern struct Sprite G_h01_781E;
extern struct Sprite G_h01_7854;
extern struct Sprite G_h01_79B6;
extern struct Sprite G_h01_79EC;
extern struct Sprite G_h01_7A22;
extern struct Sprite G_h01_7A58;
extern struct Sprite G_h01_741C;
extern struct Sprite G_h01_7452;
extern struct Sprite G_h01_74F4;
extern struct Sprite G_h01_788A;
extern struct Sprite G_h01_78F6;
extern struct Sprite G_h01_792C;
extern struct Sprite G_h01_7746;
extern struct Sprite G_h01_7560;
extern struct Sprite G_h01_7596[8];

/* One round in the caves; 1 when the party finds the chest. Each move and every fifteenth pass without one
 * burn the torch down by a unit. */
recovered(map)
int map;
{
    long main_archive;
    long cave_archive;
    int i;
    int j;
    char *maps;
    short *cell;
    long unused;
    char *text;
    char unused_1;
    char line[80];
    int action;
    char unused_2;
    char last_move;
    char unused_move;
    char has_blinked;
    unsigned int idle_passes;
    unsigned int mummy_wait;
    int mummy_last_cell;
    int dx;
    int dy;
    char mummy_has_moved;
    char unused_4;
    char mummy_patience;
    char has_bumped;
    int has_won;
    int unused_3;

    has_bumped = 0;
    has_won = 0;
    G_h01_5E5E = 0;
    action = 0;
    has_blinked = 0;
    idle_passes = 0;
    mummy_wait = 0;
    mummy_last_cell = 0;
    G_h01_79A6 = 0;
    mummy_has_moved = 0;
    unused_4 = 0;
    main_archive = G_h01_46DA;
    for (i = 0; i < CELLS; i++)
        G_h01_4356[i] = 0;

    /* The map: eight rows of eight cells as text. */
    F_h00_0FDE(2);
    G_h01_46DA = F_h00_86DC("DT2:cavemaps.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    maps = F_h00_291E(map, 0L);
    text = *(char **)(maps + 2);
    for (i = 0; i < CELLS; i += 8) {
        text = (char *)F_h00_0976(text, line);
        F_h00_704E(line, "%d %d %d %d %d %d %d %d", &G_h01_4356[i], &G_h01_4356[i + 1], &G_h01_4356[i + 2],
               &G_h01_4356[i + 3], &G_h01_4356[i + 4], &G_h01_4356[i + 5], &G_h01_4356[i + 6],
               &G_h01_4356[i + 7]);
    }
    F_h00_3C0E(maps);
    F_h00_868C(G_h01_46DA);

    F_h00_0FDE(2);
    G_h01_46DA = F_h00_86DC("DT2:exp.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    cave_archive = G_h01_46DA;
    F_h00_291E(17, &G_h01_730E);
    G_h01_730E.x = 82;
    G_h01_730E.y = 38;
    if (G_h01_79AA != 0) {
        F_h00_291E(18, &G_h01_7344);
        F_h00_291E(19, &G_h01_737A);
        F_h00_291E(20, &G_h01_73E6);
        F_h00_291E(21, &G_h01_73B0);
    }
    F_h00_291E(4, &G_h01_79B6);
    G_h01_79B6.x = 220;
    G_h01_79B6.y = 40;
    F_h00_291E(5, &G_h01_79EC);
    G_h01_79EC.x = 0;
    G_h01_79EC.y = 144;
    F_h00_291E(6, &G_h01_7A22);
    G_h01_7A22.x = 240;
    G_h01_7A22.y = 122;
    F_h00_291E(3, &G_h01_7A58);
    G_h01_7A58.x = 40;
    G_h01_7A58.y = 24;
    F_h00_291E(22, &G_h01_7452);
    G_h01_7452.x = 71;
    G_h01_7452.y = 141;
    F_h00_291E(23, &G_h01_741C);
    G_h01_741C.x = 176;
    G_h01_741C.y = 110;
    F_h00_291E(26, &G_h01_74F4);
    G_h01_74F4.x = 141;
    G_h01_74F4.y = 3;
    F_h00_291E(37, &G_h01_7746);
    G_h01_7746.x = 112;
    G_h01_7746.y = 137;
    F_h00_291E(38, &G_h01_777C);
    F_h00_291E(39, &G_h01_77B2);
    F_h00_291E(40, &G_h01_77E8);
    F_h00_291E(41, &G_h01_781E);
    F_h00_291E(42, &G_h01_7854);
    F_h00_291E(43, &G_h01_788A);
    G_h01_777C.x = G_h01_730E.x + 16;
    G_h01_77B2.x = G_h01_730E.x + 28;
    G_h01_77E8.x = G_h01_730E.x + 53;
    G_h01_781E.x = G_h01_730E.x + 99;
    G_h01_7854.x = G_h01_730E.x + 112;
    G_h01_777C.y = G_h01_730E.y + 61;
    G_h01_77B2.y = G_h01_730E.y + 39;
    G_h01_77E8.y = G_h01_730E.y + 15;
    G_h01_781E.y = G_h01_730E.y + 41;
    G_h01_7854.y = G_h01_730E.y + 59;
    G_h01_788A.x = 160;
    G_h01_788A.y = 115;
    G_h01_7998 = 0;
    G_h01_7998 = F_h00_291E(47, G_h01_7998);
    F_h00_291E(14, &G_h01_726C);
    G_h01_79AC = LONG_TORCH;
    F_h00_4EC6();
    F_h00_0FDE(2);
    F_h00_4D04(21);
    G_h01_46DA = cave_archive;
    F_h00_0FDE(2);
    F_h00_2816(G_h01_46DA);
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h00_34E0(&G_h01_7746);

    unused = (long)(cell = G_h01_4356);
    F_h10_2160(cell);
    for (i = 0; i < CELLS; i++, cell++) {
        if (*cell & FINISH)
            G_h01_79A8 = i;
        else if (*cell & VISITED)
            G_h01_799E = i;
    }
    for (;;) {
        if ((G_h01_79A0 = F_h00_463E() & 63) != G_h01_799E)
            break;
    }
    cell = G_h01_4356 + G_h01_799E;
    G_h01_79B2 = 1;
    last_move = 0;
    unused_move = 0;
    G_h01_79A2 = 0;
    G_h01_79A4 = 0;
    G_h01_79A5 = 0;
    switch (G_h01_46E0) {
    case 0:
        mummy_patience = 20;
        G_h01_79AE = 64;
        break;
    case 1:
        mummy_patience = 16;
        G_h01_79AE = 48;
        break;
    case 2:
        mummy_patience = 7;
        G_h01_79AE = 32;
        break;
    }
    G_h01_79B0 = G_h01_79AE >> 2;
    F_h00_57D2(NO_SOUND);
    G_h01_2C26 = 0;
    G_h01_2C2C = 0;
    F_h00_330E();
    F_h00_435E();

    for (;;) {
        if (G_h01_799E == G_h01_79A8)
            break;
        G_h01_799C = F_h10_2BCA(G_h01_79A8, G_h01_799E);
        if (G_h01_79B2 != 0) {
            G_h01_79A4++;
            if (G_h01_79A4 == (G_h01_79AE >> 1) && G_h01_79AC == LONG_TORCH) {
                FREE_SPRITE(G_h01_726C);
                G_h01_79AC = HALF_TORCH;
                F_h00_0FDE(2);
                F_h00_291E(15, &G_h01_72A2);
            } else if (G_h01_79A4 == (G_h01_79AE - G_h01_79B0) &&
                       G_h01_79AC == HALF_TORCH) {
                FREE_SPRITE(G_h01_72A2);
                G_h01_79AC = SHORT_TORCH;
                F_h00_0FDE(2);
                F_h00_291E(16, &G_h01_72D8);
            }
            if ((*cell & SLIME_PIT) != 0)
                G_h01_79A6 = 1;
            mummy_wait++;
            F_h00_330E();
            F_h00_0FDE(2);
            F_h00_291E(0, G_h01_46CE);
            F_h10_2FA0(cell, 1);
            if (last_move == 0 || G_h01_79AA != 0)
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            if (G_h01_79A4 > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0)
                F_h00_34E0(&G_h01_788A);
            F_h00_307C();
            F_h10_2FA0(cell, 0);
            if (last_move == 0 || G_h01_79AA != 0)
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            if (G_h01_79A4 > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0)
                F_h00_34E0(&G_h01_788A);
            F_h00_307C();
            G_h01_46D6 = G_h01_16A6;
            F_h00_31AA(G_h01_16A6);
            G_h01_79B2 = 0;
            if (G_h01_79AA != 0) {
                if (G_h01_79A4 > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0) {
                    F_h10_2FA0(cell, 0);
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_86A8(50L);
                    G_h01_46E6 += 50;
                    F_h00_57D2(32);
                    F_h00_35DC(132, 128, "$50", 14, 0, 0);
                    F_h00_307C();
                    DRAW_BACKGROUND();
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                    DRAW_BACKGROUND();
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                }
            } else {
                if (last_move == 1) {
                    F_h00_291E(10, &G_h01_7236);
                    F_h10_2CF4(3, 13, G_h01_0476, PARTY_WALKS_RIGHT, cell);
                } else if (last_move == 2) {
                    F_h00_291E(11, &G_h01_7236);
                    F_h10_2CF4(0, 12, G_h01_04DA, PARTY_WALKS_FRONT, cell);
                } else if (last_move == 3) {
                    F_h00_291E(12, &G_h01_7236);
                    F_h10_2CF4(0, 13, G_h01_053E, PARTY_WALKS_BACK, cell);
                } else if (last_move == 4) {
                    F_h00_291E(13, &G_h01_7236);
                    F_h10_2CF4(3, 15, G_h01_059A, PARTY_WALKS_LEFT, cell);
                }
                for (i = 0; i < 2; i++) {
                    DRAW_BACKGROUND();
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                }
            }
            *cell = *cell | VISITED;
            if ((*cell & SLIME_PIT) == SLIME_PIT) {
                action = FELL_INTO_SLIME;
                break;
            }
            if (G_h01_79A4 >= G_h01_79AE) {
                action = TORCH_IS_OUT;
                break;
            }
            if (G_h01_79AA == 0) {
                F_h00_0FDE(2);
                if (*cell & WAY_LEFT) {
                    F_h00_291E(18, &G_h01_7344);
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                    G_h01_79B4 |= 1;
                }
                if (*cell & WAY_FRONT) {
                    F_h00_291E(19, &G_h01_737A);
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                    G_h01_79B4 |= 1;
                }
                if (*cell & WAY_BACK) {
                    F_h00_291E(20, &G_h01_73E6);
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                    G_h01_79B4 |= 1;
                }
                if (*cell & WAY_RIGHT) {
                    F_h00_291E(21, &G_h01_73B0);
                    F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                    F_h00_307C();
                    G_h01_79B4 |= 1;
                }
                F_h00_57D2(BUTTON_SOUND);
            }
            F_h00_435E();
        }
        action = 0;
        action = F_h00_4376();

        if ((action & 31) == UP || (action & 31) == UP_RIGHT) {
            if (*cell & WAY_BACK) {
                F_h10_2634(&G_h01_73E6, PARTY_STANDS, LOOKS_BACK);
                has_bumped = 0;
            } else {
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    F_h00_57D2(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == RIGHT || (action & 31) == DOWN_RIGHT) {
            if (*cell & WAY_RIGHT) {
                F_h10_2634(&G_h01_73B0, PARTY_STANDS, LOOKS_RIGHT);
                has_bumped = 0;
            } else {
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    F_h00_57D2(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == LEFT || (action & 31) == UP_LEFT) {
            if (*cell & WAY_LEFT) {
                F_h10_2634(&G_h01_7344, PARTY_STANDS, LOOKS_LEFT);
                has_bumped = 0;
            } else {
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    F_h00_57D2(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == DOWN || (action & 31) == DOWN_LEFT) {
            if (*cell & WAY_FRONT) {
                F_h10_2634(&G_h01_737A, PARTY_STANDS, LOOKS_FRONT);
                has_bumped = 0;
            } else {
                F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    F_h00_57D2(70);
                    has_bumped = 1;
                }
            }
        } else {
            F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            has_bumped = 0;
            if ((F_h00_463E() & 255) > 230 && has_blinked == 0) {
                has_blinked = F_h00_463E() % 5;
                if (has_blinked == 0)
                    F_h00_34E0(&G_h01_777C);
                else if (has_blinked == 1)
                    F_h00_34E0(&G_h01_77B2);
                else if (has_blinked == 2)
                    F_h00_34E0(&G_h01_77E8);
                else if (has_blinked == 3)
                    F_h00_34E0(&G_h01_781E);
                else
                    F_h00_34E0(&G_h01_7854);
                has_blinked = 1;
            } else {
                has_blinked = 0;
            }
            if (idle_passes > 14) {
                G_h01_79A4++;
                idle_passes = 0;
                if (G_h01_79A4 == (G_h01_79AE >> 1) && G_h01_79AC == LONG_TORCH) {
                    FREE_SPRITE(G_h01_726C);
                    G_h01_79AC = HALF_TORCH;
                    F_h00_0FDE(2);
                    F_h00_291E(15, &G_h01_72A2);
                } else if (G_h01_79A4 == (G_h01_79AE - G_h01_79B0) &&
                           G_h01_79AC == HALF_TORCH) {
                    FREE_SPRITE(G_h01_72A2);
                    G_h01_79AC = SHORT_TORCH;
                    F_h00_0FDE(2);
                    F_h00_291E(16, &G_h01_72D8);
                }
                if (G_h01_79A4 >= G_h01_79AE) {
                    action = TORCH_IS_OUT;
                    break;
                }
            }
        }

        mummy_has_moved = 0;
        if (mummy_wait++ > mummy_patience) {
            if ((G_h01_799E - ROW == G_h01_79A0 && (G_h01_4356[G_h01_79A0] & WAY_FRONT)) ||
                (G_h01_799E - 1 == G_h01_79A0 && (G_h01_4356[G_h01_79A0] & WAY_RIGHT)) ||
                (G_h01_799E + 1 == G_h01_79A0 && (G_h01_4356[G_h01_79A0] & WAY_LEFT)) ||
                (G_h01_799E + ROW == G_h01_79A0 && (G_h01_4356[G_h01_79A0] & WAY_BACK)) ||
                (G_h01_799E - ROW == G_h01_79A0 && (G_h01_4356[G_h01_79A0] & WAY_LEFT)) ||
                G_h01_79A0 == G_h01_799E) {
                if (G_h01_799E + 1 == G_h01_79A0 || G_h01_79A0 == G_h01_799E)
                    G_h01_79A0 = G_h01_799E - ROW;
                else if (G_h01_799E + ROW == G_h01_79A0)
                    G_h01_79A0 = G_h01_799E - 1;
                G_h01_79A6 = 1;
                action = CAUGHT_BY_MUMMY;
                break;
            }
            if ((unsigned int)G_h01_799C <= 6) {
                dx = F_h10_2B8A();
                dy = F_h10_2BAC();
                if (dy == 0) {
                    if (dx < 0)
                        mummy_wait = 0;
                    else if (dx > 0)
                        mummy_wait = 1;
                } else if (dy < 0) {
                    mummy_wait = 2;
                } else if (dy > 0) {
                    mummy_wait = 3;
                }
            } else {
                mummy_wait = F_h00_463E() & 3;
            }
            switch (mummy_wait) {
            case 0:
                if (G_h01_79A0 > 0 && (G_h01_79A0 & 7) != 0 &&
                    mummy_last_cell + 1 != G_h01_79A0) {
                    if (G_h01_799E + 1 == G_h01_79A0 &&
                        (G_h01_4356[G_h01_79A0] & WAY_LEFT) == 0)
                        ;
                    else {
                        mummy_last_cell = G_h01_79A0;
                        G_h01_79A0--;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 1:
                if (G_h01_79A0 + 1 <= 63 && (G_h01_79A0 & 7) != 7 &&
                    G_h01_79A0 + 1 != mummy_last_cell) {
                    if (G_h01_799E == G_h01_79A0 + 1 &&
                        (G_h01_4356[G_h01_79A0] & WAY_RIGHT) == 0)
                        ;
                    else {
                        mummy_last_cell = G_h01_79A0;
                        G_h01_79A0++;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 2:
                if (G_h01_79A0 >= 8 && mummy_last_cell + 8 != G_h01_79A0) {
                    if (G_h01_799E + ROW == G_h01_79A0 &&
                        (G_h01_4356[G_h01_79A0] & WAY_BACK) == 0)
                        ;
                    else {
                        mummy_last_cell = G_h01_79A0;
                        G_h01_79A0 -= ROW;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 3:
                if (G_h01_79A0 + ROW <= 63 && mummy_last_cell != G_h01_79A0 + ROW) {
                    if (G_h01_799E == G_h01_79A0 + ROW &&
                        (G_h01_4356[G_h01_79A0] & WAY_FRONT) == 0)
                        ;
                    else {
                        mummy_last_cell = G_h01_79A0;
                        G_h01_79A0 += ROW;
                        mummy_has_moved = 1;
                    }
                }
                break;
            }
            mummy_wait = 0;
            if (mummy_has_moved != 0) {
                F_h00_57D2(82);
                mummy_has_moved = 0;
            }
        }
        if (idle_passes++ > 60000)
            idle_passes = 0;
        F_h00_307C();
        if ((action & FIRE) && ((action & 31) == UP || (action & 31) == UP_RIGHT)) {
            if (*cell & WAY_BACK) {
                F_h00_0FDE(2);
                F_h00_57D2(BUTTON_SOUND);
                F_h10_25A2(cell);
                cell -= ROW;
                G_h01_799E -= ROW;
                last_move = 3;
                G_h01_79B2 = 1;
                mummy_wait++;
                if (G_h01_79AA == 0) {
                    F_h00_0FDE(2);
                    F_h00_291E(12, &G_h01_7236);
                    unused_move = last_move;
                    F_h10_2CF4(0, 10, G_h01_0572, PARTY_WALKS_BACK, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == DOWN || (action & 31) == DOWN_LEFT)) {
            if (*cell & WAY_FRONT) {
                F_h00_57D2(BUTTON_SOUND);
                F_h10_25A2(cell);
                cell += ROW;
                G_h01_799E += ROW;
                G_h01_79B2 = 1;
                last_move = 2;
                mummy_wait++;
                if (G_h01_79AA == 0) {
                    F_h00_0FDE(2);
                    F_h00_291E(11, &G_h01_7236);
                    unused_move = last_move;
                    F_h10_2CF4(0, 13, G_h01_050A, PARTY_WALKS_FRONT, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == RIGHT || (action & 31) == DOWN_RIGHT)) {
            if (*cell & WAY_RIGHT) {
                F_h00_57D2(BUTTON_SOUND);
                F_h10_25A2(cell);
                cell += 1;
                G_h01_799E += 1;
                G_h01_79B2 = 1;
                last_move = 1;
                mummy_wait++;
                if (G_h01_79AA == 0) {
                    F_h00_0FDE(2);
                    F_h00_291E(10, &G_h01_7236);
                    unused_move = last_move;
                    F_h10_2CF4(1, 12, G_h01_04AA, PARTY_WALKS_RIGHT, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == LEFT || (action & 31) == UP_LEFT)) {
            if (*cell & WAY_LEFT) {
                F_h00_57D2(BUTTON_SOUND);
                F_h10_25A2(cell);
                cell -= 1;
                G_h01_799E -= 1;
                G_h01_79B2 = 1;
                last_move = 4;
                mummy_wait++;
                if (G_h01_79AA == 0) {
                    F_h00_0FDE(2);
                    F_h00_291E(13, &G_h01_7236);
                    unused_move = last_move;
                    F_h10_2CF4(2, 13, G_h01_05D6, PARTY_WALKS_LEFT, cell);
                }
            }
        }
        action = 0;
    }

    if (action == TORCH_IS_OUT) {
        FREE_SPRITE(G_h01_79B6);
        FREE_SPRITE(G_h01_79EC);
        FREE_SPRITE(G_h01_7A58);
        FREE_SPRITE(G_h01_7A22);
        has_won = 0;
        F_h10_3288();
        F_h00_3B84(G_h01_7998);
        F_h10_25A2(cell);
    } else if (action == CAUGHT_BY_MUMMY) {
        FREE_SPRITE(G_h01_79B6);
        FREE_SPRITE(G_h01_79EC);
        FREE_SPRITE(G_h01_7A58);
        FREE_SPRITE(G_h01_7A22);
        has_won = 0;
        F_h00_0FDE(2);
        F_h00_291E(46, &G_h01_792C);
        F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
        G_h01_792C.x = 102;
        G_h01_792C.y = 200 - G_h01_792C.frame_rows;
        F_h00_291E(29, &G_h01_7596[0]);
        F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
        G_h01_7596[0].x = 76;
        G_h01_7596[0].y = 43;
        F_h00_34E0(&G_h01_792C);
        F_h00_57D2(83);
        F_h00_307C();
        F_h00_291E(30, &G_h01_7596[1]);
        F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
        G_h01_7596[1].x = 70;
        G_h01_7596[1].y = 43;
        F_h00_34E0(&G_h01_792C);
        F_h00_307C();
        DRAW_BACKGROUND();
        F_h00_34E0(&G_h01_792C);
        KEEP_SCREEN_AS_BACKGROUND();
        for (i = 0; i < 16; i++) {
            F_h00_8A46(G_h01_46CE, 64L, 5L, G_h01_46D2, 64L, 5L, 176L, 195L, 192L, 255L,
                      0L);
            F_h00_34E0(G_h01_7596 + (i & 1));
            F_h00_34E0(&G_h01_792C);
            F_h00_307C();
        }
        FREE_SPRITE(G_h01_7596[1]);
        FREE_SPRITE(G_h01_7596[0]);
        FREE_SPRITE(G_h01_792C);
        F_h10_25A2(cell);
        F_h00_3B84(G_h01_7998);
        F_h00_330E();
        WAIT_FOR_SOUND();
    } else if (action == FELL_INTO_SLIME) {
        FREE_SPRITE(G_h01_79B6);
        FREE_SPRITE(G_h01_79EC);
        FREE_SPRITE(G_h01_7A58);
        FREE_SPRITE(G_h01_7A22);
        has_won = 0;
        F_h00_0FDE(2);
        F_h00_291E(28, &G_h01_7560);
        for (i = 0; i < 2; i++) {
            DRAW_BACKGROUND();
            F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
            F_h00_307C();
        }
        F_h00_291E(29, &G_h01_7596[0]);
        G_h01_7596[0].x = 76;
        G_h01_7596[0].y = 43;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        F_h00_291E(30, &G_h01_7596[1]);
        G_h01_7596[1].x = 70;
        G_h01_7596[1].y = 43;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        F_h00_291E(31, &G_h01_7596[2]);
        G_h01_7596[2].x = 88;
        G_h01_7596[2].y = 43;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        F_h00_291E(32, &G_h01_7596[3]);
        G_h01_7596[3].x = 90;
        G_h01_7596[3].y = 43;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        F_h00_291E(33, &G_h01_7596[4]);
        G_h01_7596[4].x = 88;
        G_h01_7596[4].y = 64;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        F_h00_291E(34, &G_h01_7596[5]);
        G_h01_7596[5].x = 70;
        G_h01_7596[5].y = 73;
        F_h10_2634(&G_h01_7560, PARTY_STANDS, SLIPS);
        F_h00_307C();
        FREE_SPRITE(G_h01_7560);
        F_h00_3B84(G_h01_7998);
        F_h00_291E(35, &G_h01_7596[6]);
        G_h01_7596[6].x = 61;
        G_h01_7596[6].y = 54;
        F_h00_291E(36, &G_h01_7596[7]);
        G_h01_7596[7].x = 70;
        G_h01_7596[7].y = 42;
        F_h00_57D2(NO_SOUND);
        for (i = 0; i < 2; i++) {
            DRAW_BACKGROUND();
            F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            F_h00_307C();
        }
        F_h00_4EC6();
        F_h00_0FDE(2);
        F_h00_4D04(22);
        F_h00_0FDE(2);
        F_h00_2816(G_h01_46DA);
        F_h00_57D2(72);
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) {
                if (j == 0)
                    DRAW_BACKGROUND();
                else
                    F_h00_8A46(G_h01_46CE, 64L, 40L, G_h01_46D2, 64L, 40L, 176L, 160L,
                              192L, 255L, 0L);
                F_h00_34E0(G_h01_7596 + i);
                F_h00_307C();
            }
            if (j == 0)
                DRAW_BACKGROUND();
            else
                F_h00_8A46(G_h01_46CE, 64L, 40L, G_h01_46D2, 64L, 40L, 176L, 160L, 192L,
                          255L, 0L);
            F_h00_34E0(&G_h01_7596[1]);
            F_h00_307C();
        }
        for (i = 0; i < 3; i++) {
            F_h00_8A46(G_h01_46CE, 64L, 40L, G_h01_46D2, 64L, 40L, 176L, 160L, 192L, 255L,
                      0L);
            F_h00_34E0(G_h01_7596 + i);
            F_h00_307C();
        }
        F_h00_4EC6();
        F_h00_0FDE(2);
        F_h00_4D04(40);
        F_h00_0FDE(2);
        F_h00_2816(G_h01_46DA);
        F_h00_57D2(71);
        for (i = 3; i < 8; i++) {
            F_h00_8A46(G_h01_46CE, 64L, 10L, G_h01_46D2, 64L, 10L, 176L, 190L, 192L, 255L,
                      0L);
            F_h00_34E0(G_h01_7596 + i);
            F_h00_307C();
            F_h00_86A8(1L);
        }
        DRAW_BACKGROUND();
        F_h00_307C();
        for (i = 0; i < 8; i++)
            FREE_SPRITE(G_h01_7596[i]);
        WAIT_FOR_SOUND();
    } else {
        G_h01_79A6 = 1;
        F_h10_25A2(cell);
        F_h00_0FDE(2);
        F_h00_291E(44, &G_h01_78C0);
        F_h00_291E(45, &G_h01_78F6);
        G_h01_78F6.x = 96;
        G_h01_78F6.y = 94;
        F_h00_330E();
        F_h00_291E(0, G_h01_46CE);
        F_h10_2FA0(cell, 0);
        F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
        F_h00_34E0(&G_h01_78F6);
        F_h00_34E0(&G_h01_7452);
        F_h00_307C();
        G_h01_46D6 = G_h01_16A6;
        F_h00_31AA(G_h01_16A6);
        F_h10_2FA0(cell, 0);
        F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
        F_h00_34E0(&G_h01_78F6);
        F_h00_34E0(&G_h01_7452);
        F_h00_307C();
        for (i = 0; i < 3; i++) {
            DRAW_BACKGROUND();
            F_h10_2634(&G_h01_730E, PARTY_STANDS, AHEAD);
            F_h00_34E0(&G_h01_78F6);
            F_h00_34E0(&G_h01_7452);
            F_h00_307C();
        }
        G_h01_79A6 = 2;
        F_h00_4EC6();
        F_h00_0FDE(2);
        F_h00_4D04(24);
        F_h00_0FDE(2);
        F_h00_2816(G_h01_46DA);
        F_h00_57D2(73);
        for (i = 0; i < 10; i++) {
            DRAW_BACKGROUND();
            F_h10_2634(&G_h01_78C0, PARTY_STANDS, AHEAD);
            F_h00_34E0(&G_h01_78F6);
            F_h00_34E0(&G_h01_7452);
            F_h00_307C();
        }
        FREE_SPRITE(G_h01_78C0);
        FREE_SPRITE(G_h01_78F6);
        FREE_SPRITE(G_h01_79B6);
        FREE_SPRITE(G_h01_79EC);
        FREE_SPRITE(G_h01_7A58);
        FREE_SPRITE(G_h01_7A22);
        has_won = 1;
        WAIT_FOR_SOUND();
        F_h00_4EC6();
        F_h00_3B84(G_h01_7998);
    }

    F_h00_57D2(NO_SOUND);
    switch (G_h01_79AC) {
    case LONG_TORCH:
        FREE_SPRITE(G_h01_726C);
        break;
    case HALF_TORCH:
        FREE_SPRITE(G_h01_72A2);
        break;
    case SHORT_TORCH:
        FREE_SPRITE(G_h01_72D8);
        break;
    }
    FREE_SPRITE(G_h01_7452);
    FREE_SPRITE(G_h01_741C);
    FREE_SPRITE(G_h01_730E);
    if (G_h01_79AA != 0) {
        FREE_SPRITE(G_h01_7344);
        FREE_SPRITE(G_h01_737A);
        FREE_SPRITE(G_h01_73B0);
        FREE_SPRITE(G_h01_73E6);
    }
    FREE_SPRITE(G_h01_74F4);
    FREE_SPRITE(G_h01_777C);
    FREE_SPRITE(G_h01_77B2);
    FREE_SPRITE(G_h01_77E8);
    FREE_SPRITE(G_h01_781E);
    FREE_SPRITE(G_h01_7854);
    FREE_SPRITE(G_h01_7746);
    FREE_SPRITE(G_h01_788A);
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
    F_h00_330E();
    F_h00_4EC6();
    if (has_won == 0) {
        F_h00_0FDE(1);
        F_h00_2816(G_h01_46DA);
        F_h00_330E();
        F_h00_291E(34, G_h01_46CE);
        DRAW_BACKGROUND();
        F_h00_35DC(176, 60, "Launchpad McQuack", 1, 0);
        F_h00_35DC(188, 76, "saves the day!", 1, 0);
        F_h00_307C();
        G_h01_46D6 = G_h01_1726;
        F_h00_31AA(G_h01_1726);
        if (F_h00_134C(20) != 0)
            F_h00_57D2(BUTTON_SOUND);
        F_h00_4EC6();
    }
    return has_won;
}
