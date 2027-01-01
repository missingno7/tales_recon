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

#define UP 1
#define RIGHT 3
#define DOWN 5
#define LEFT 7
#define FIRE 0x80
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
extern int F_h00_435E();
extern int F_h00_4376();
#define WALK 1
#define FALL 2
#define JUMP_OFF 3
#define LEAP 4
#define STAND 5
#define HANG 8
#define DUCK 10
#define CLIMB_FROM_HIPPO 12
#define CLIMB_TO_RIVER 13
#define REACH_LEFT 16
#define REACH_RIGHT 17
#define JUMP 18
#define REACH_UP 19
#define CLIMB_UP 20
#define CLIMB_DOWN 21
#define COLUMN_WIDTH 53
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
#define FIND_PLAYER_ON_MAP() \
    G_h01_94BA = PLAYER_MIDDLE_X / COLUMN_WIDTH; \
    G_h01_94BC = (G_h01_94C0 - 16) >> 5
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_7A90;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_94B6;
extern int G_h01_94D8;
extern int G_h01_34E6;
extern int G_h01_94B8;
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_945C[40];

/* Turns one key into the next state. Only a standing or hanging player obeys. */
void F_h11_063A()
{
    unsigned int action;
    int unused_row;
    int changed_vine;
    int old_state;
    int old_direction;
    struct Tile *platform;

    changed_vine = 0;
    old_state = G_h01_94AE;
    old_direction = G_h01_94B0;
    platform = &G_h01_8BEC[G_h01_94D6];
    action = F_h00_4376();
    G_h01_7A90 = action;

    if (action & FIRE)
        action |= FIRE;
    if (G_h01_34E6 > 0) {
        --G_h01_34E6;
        return;
    }

    if (G_h01_94AE == STAND) {
        switch (action) {
        case RIGHT:
            G_h01_94AE = WALK;
            if (G_h01_94B0 == 0)
                G_h01_94B0 = 1;
            if (PLAYER_MIDDLE_X + 20 > F_h11_5A12(0, G_h01_94BA)) {
                if (G_h01_94B4) {
                    G_h01_94C0 = platform->row * 32 + 16;
                    F_h11_5EC0(G_h01_94D6);
                } else if (!G_h01_94B6 && !G_h01_8B1C[G_h01_94BA + 1][G_h01_94BC]) {
                    if (F_h11_5AB0(1, 3, &unused_row) ||
                        (G_h01_94BC == 2 &&
                         F_h11_3F90((8 >> G_h01_94B0) + G_h01_94BE + 16) > 0))
                        G_h01_94AE = LEAP;
                }
            }
            break;

        case LEFT:
            if (G_h01_94BE - 16 <= 0) {
                G_h01_94AE = STAND;
                break;
            } else {
                G_h01_94AE = WALK;
                if (G_h01_94B0 == 1)
                    G_h01_94B0 = 0;
                if (PLAYER_MIDDLE_X - 18 < F_h11_5A62(0, G_h01_94BA)) {
                    if (G_h01_94B4 && G_h01_8B1C[G_h01_94BA + 1][platform->row]) {
                        G_h01_94C0 = platform->row * 32 + 16;
                        F_h11_5EC0(G_h01_94D6);
                    } else if (!G_h01_94B6 && !G_h01_8B1C[G_h01_94BA - 1][G_h01_94BC]) {
                        if (F_h11_5AB0(0, 3, &unused_row) ||
                            (G_h01_94BC == 2 &&
                             F_h11_3F90((8 >> G_h01_94B0) + G_h01_94BE - 16) > 0))
                            G_h01_94AE = LEAP;
                    }
                }
            }
            break;

        case FIRE:
            G_h01_94AE = JUMP;
            break;

        case UP:
            if (G_h01_94B4 && G_h01_94B0 == 1) {
                G_h01_94AE = JUMP_OFF;
            } else if (F_h11_5AB0(2, 2, &unused_row)) {
                if (G_h01_94B6) {
                    G_h01_94B6 = 0;
                    G_h01_94C0 = 130;
                    G_h01_94BC = (G_h01_94C0 - 16) >> 5;
                    G_h01_94AE = CLIMB_FROM_HIPPO;
                } else
                    G_h01_94AE = CLIMB_UP;
            } else {
                if (G_h01_945C[G_h01_94BA]) {
                    if (G_h01_94B6) {
                        G_h01_94AE = REACH_UP;
                    } else if (G_h01_94B0 == 1 && G_h01_945C[G_h01_94BA + 1]) {
                        G_h01_94AE = REACH_RIGHT;
                    } else if (G_h01_94B0 == 0 && G_h01_945C[G_h01_94BA - 1]) {
                        G_h01_94AE = REACH_LEFT;
                    } else {
                        G_h01_94AE = REACH_UP;
                    }
                } else {
                    G_h01_94AE = REACH_UP;
                }
            }
            break;

        case DOWN:
            if (G_h01_94B6)
                G_h01_94AE = DUCK;
            else if (PLAYER_FEET_ROW >= 2) {
                if (G_h01_94B4) {
                    G_h01_94C0 = platform->row * 32 + 16;
                    F_h11_5EC0(G_h01_94D6);
                }
                G_h01_94AE = CLIMB_TO_RIVER;
            } else
                G_h01_94AE = CLIMB_DOWN;
            break;

        default:
            ++G_h01_94B8;
            break;
        }
    } else if (G_h01_94AE == HANG) {
        G_h01_34E6 = 2;
        switch (action) {
        case DOWN:
            ++G_h01_94BC;
            G_h01_94C0 = G_h01_94BC * 32 + 16;
            G_h01_94D8 = 0;
            if (G_h01_94C0 + 16 > 112)
                G_h01_94AE = FALL;
            else
                G_h01_94AE = STAND;
            break;

        case RIGHT:
            if (F_h11_6F78(G_h01_94D8 + 1, PLAYER_MIDDLE_X, G_h01_94C0 + 16, 256)) {
                ++G_h01_94D8;
                changed_vine = 1;
            } else {
                ++G_h01_94BC;
                G_h01_94C0 = G_h01_94BC * 32 + 16;
                if (G_h01_94C0 + 16 > 112)
                    G_h01_94AE = FALL;
                else
                    G_h01_94AE = STAND;
                G_h01_94D8 = 0;
            }
            break;

        case LEFT:
            if (F_h11_6F78(G_h01_94D8 - 1, PLAYER_MIDDLE_X, G_h01_94C0 + 16, 256)) {
                --G_h01_94D8;
                changed_vine = 1;
            } else {
                ++G_h01_94BC;
                G_h01_94C0 = G_h01_94BC * 32 + 16;
                G_h01_94D8 = 0;
                if (G_h01_94C0 + 16 > 112)
                    G_h01_94AE = FALL;
                else
                    G_h01_94AE = STAND;
            }
            break;

        default:
            G_h01_34E6 = 0;
            break;
        }
    }

    if (!changed_vine && (G_h01_94AE != old_state || G_h01_94B0 != old_direction))
        F_h11_4B0C(G_h01_94AE);
    FIND_PLAYER_ON_MAP();
    F_h00_435E();
}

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
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define JUMP_OFF 3
#define LEAP 4
#define STAND 5
#define SPLASH 6
#define LOST 7
#define HANG 8
#define DUCK 10
#define CLIMB_FROM_HIPPO 12
#define CLIMB_TO_RIVER 13
#define KNOCKED 14
#define REACH_LEFT 16
#define REACH_RIGHT 17
#define JUMP 18
#define REACH_UP 19
#define CLIMB_UP 20
#define CLIMB_DOWN 21
#define COLUMN_WIDTH 53
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
#define FIND_PLAYER_ON_MAP() \
    G_h01_94BA = PLAYER_MIDDLE_X / COLUMN_WIDTH; \
    G_h01_94BC = (G_h01_94C0 - 16) >> 5
#define LEFT_FOOT ((char *)&G_h01_94B2)[1]
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_94AE;
extern int G_h01_94E6;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94BC;
extern struct Sprite *G_h01_94DA;
extern int G_h01_94DE;
extern int G_h01_94E0;
extern int G_h01_94B2;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern int G_h01_94D8;
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_945C[40];

/* The player's state after its animation moved on: where a jump, a climb or a fall ends. */
F_h11_0D8E()
{
    int top_x;
    int top_y;
    int hippo;
    int found;
    int done;
    int old_state;
    int is_at_end;
    char *unused;

    done = 0;
    old_state = G_h01_94AE;
    is_at_end = (G_h01_94DE + 1 >= G_h01_94E0);
    unused = (char *)G_h01_8BEC + ((long)G_h01_94D6 * 52);
    if (G_h01_94E6 > 0)
        return;
    FIND_PLAYER_ON_MAP();

    switch (G_h01_94AE) {
    case REACH_UP:
        if (is_at_end) {
            G_h01_94C0 += 8;
            G_h01_94AE = STAND;
        }
        break;
    case JUMP:
        if (is_at_end) {
            G_h01_94AE = STAND;
            G_h01_94BE += G_h01_94B0 == 0 ? 14 : -14;
        }
        break;
    case REACH_RIGHT:
        if (is_at_end) {
            if ((found = G_h01_945C[G_h01_94BA]) != 0 &&
                F_h11_6F78(found, G_h01_94BE + 15, G_h01_94C0 + 24, 324)) {
                G_h01_94D8 = found;
                G_h01_94AE = HANG;
            } else {
                G_h01_94AE = FALL;
            }
        }
        break;
    case REACH_LEFT:
        if (is_at_end) {
            if ((found = G_h01_945C[G_h01_94BA]) != 0 &&
                F_h11_6F78(found, G_h01_94BE + 4, G_h01_94C0 + 8, 324)) {
                G_h01_94D8 = found;
                G_h01_94AE = HANG;
            } else {
                G_h01_94AE = FALL;
            }
        }
        break;
    case KNOCKED:
        if (is_at_end)
            G_h01_94AE = FALL;
        break;
    case CLIMB_FROM_HIPPO:
        if (is_at_end) {
            G_h01_94C0 = ((G_h01_94C0 >> 5) << 5) + 16;
            G_h01_94AE = STAND;
        }
        break;
    case CLIMB_UP:
        if (is_at_end) {
            G_h01_94C0 += 7;
            G_h01_94AE = STAND;
        }
        break;
    case CLIMB_DOWN:
        if (is_at_end) {
            G_h01_94C0 += 6;
            G_h01_94AE = STAND;
        } else if (G_h01_94DE == 5) {
            if (G_h01_8B1C[G_h01_94BA][G_h01_94BC + 1] == 0)
                G_h01_94AE = FALL;
        }
        break;
    case CLIMB_TO_RIVER:
        if (is_at_end) {
            G_h01_94C0 += 5;
            if ((hippo = F_h11_3F90(G_h01_94BE)) >= 0) {
                G_h01_94D4 = hippo;
                F_h11_40AE(G_h01_94D4);
                G_h01_94B6 = 1;
                G_h01_94AE = STAND;
                F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
                F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
            } else {
                G_h01_94AE = FALL;
            }
        }
        break;
    case DUCK:
        if (is_at_end)
            G_h01_94AE = STAND;
        break;
    case JUMP_OFF:
        if (G_h01_94DE == 1) {
            F_h11_5EC0(G_h01_94D6);
        } else if (G_h01_94DE == 6) {
            found = G_h01_8B1C[G_h01_94BA][(G_h01_94C0 + 14) >> 5];
            if (found == 0 || (G_h01_94B4 && found == G_h01_94D6)) {
                G_h01_94AE = FALL;
                break;
            }
        } else if (is_at_end) {
            G_h01_94C0 = (PLAYER_FEET_ROW << 5) + 16;
            G_h01_94AE = STAND;
            F_h00_57D2(119);
        }
        if ((found = G_h01_945C[G_h01_94BA]) != 0 &&
            F_h11_6F78(found, PLAYER_MIDDLE_X, G_h01_94C0 + 16, 1024)) {
            G_h01_94D8 = found;
            G_h01_94AE = HANG;
        }
        break;
    case LEAP:
        if (G_h01_94DE == 4 && PLAYER_FEET_ROW > 2) {
            G_h01_94C0 += 8;
        } else if (is_at_end) {
            if (G_h01_94BC >= 3) {
                if ((hippo = F_h11_3F90(PLAYER_MIDDLE_X)) >= 0) {
                    G_h01_94D4 = hippo;
                    F_h11_40AE(G_h01_94D4);
                    F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
                    F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
                    G_h01_94B6 = 1;
                } else {
                    G_h01_94AE = SPLASH;
                }
            }
            G_h01_94AE = STAND;
            F_h00_57D2(119);
        }
        break;
    case WALK:
        if (is_at_end) {
            F_h00_57D2(10);
            LEFT_FOOT ^= 1;
            G_h01_94AE = STAND;
        }
        break;
    case FALL:
        if (G_h01_94C0 + 40 >= 154) {
            if ((hippo = F_h11_3F90(PLAYER_MIDDLE_X)) >= 0) {
                G_h01_94D4 = hippo;
                F_h11_40AE(G_h01_94D4);
                G_h01_94B6 = 1;
                G_h01_94AE = STAND;
                F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
                F_h11_415A(G_h01_94D4, &G_h01_94BE, &G_h01_94C0);
            } else {
                G_h01_94AE = SPLASH;
            }
        } else {
            G_h01_94C0 += 16;
            done = 1;
        }
        break;
    case HANG:
        F_h11_6ED6(G_h01_94D8, &top_x, &top_y, &G_h01_94BE, &G_h01_94C0);
        if (G_h01_94BE < top_x) {
            G_h01_94DA->frame = G_h01_94B0 == 1 ? 28 : 30;
            if (G_h01_94B0 == 0) {
                G_h01_94BE -= 20;
                G_h01_94C0 -= 13;
            } else {
                G_h01_94BE -= 9;
                G_h01_94C0 -= 12;
            }
        } else if (G_h01_94BE > top_x) {
            G_h01_94DA->frame = G_h01_94B0 == 1 ? 29 : 31;
            if (G_h01_94B0 == 0) {
                G_h01_94BE -= 6;
                G_h01_94C0 -= 12;
            } else {
                G_h01_94BE += 4;
                G_h01_94C0 -= 10;
            }
        } else {
            G_h01_94DA->frame = G_h01_94B0 == 1 ? 23 : 27;
            if (G_h01_94B0 == 0) {
                G_h01_94BE -= 12;
                G_h01_94C0 -= 1;
            } else {
                G_h01_94BE -= 5;
                G_h01_94C0 += 0;
            }
        }
        done = 1;
        break;
    case SPLASH:
        if (is_at_end)
            G_h01_94AE = LOST;
        break;
    default:
        done = 1;
        break;
    }

    if (!done) {
        if (old_state != G_h01_94AE)
            F_h11_4B0C(G_h01_94AE);
        else
            F_h11_4AA4();
    }
    FIND_PLAYER_ON_MAP();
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
extern int F_h00_34E0();
#define BITTEN 45
extern int G_h01_8A3E;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94C2;
extern int G_h01_94C4;
extern int G_h01_94C6;
extern int G_h01_94C8;
extern struct Sprite *G_h01_94DA;
extern struct Sprite *G_h01_94CA;
extern struct Sprite *G_h01_94CE;

/* Draws the player and keeps where he was for the two passes until his place is restored. */
F_h11_1372()
{
    long unused;

    G_h01_94C2 = G_h01_94C6;
    G_h01_94C4 = G_h01_94C8;
    G_h01_94CE = G_h01_94CA;
    G_h01_94C6 = G_h01_94BE - (G_h01_94B0 ? 16 : 0);
    G_h01_94C8 = G_h01_94C0;
    G_h01_94CA = G_h01_94DA;
    G_h01_94DA->x = G_h01_94C6 - G_h01_8A3E;
    G_h01_94DA->y = G_h01_94C0 + 1;
    if (G_h01_94AE != BITTEN)
        F_h00_34E0(G_h01_94DA);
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
#define OF_PLAYER 10
extern int G_h01_94C2;
extern int G_h01_94C4;
extern struct Sprite *G_h01_94CE;
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;

F_h11_13DC()
{
    if (G_h01_94CE == G_h01_9F4E ||
        G_h01_94CE == G_h01_9F56) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 40, 33, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 40, 33, OF_PLAYER);
    } else if (G_h01_94CE == G_h01_9F52) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 48, 41, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 48, 41, OF_PLAYER);
    } else if (G_h01_94CE == G_h01_9F8E) {
        F_h11_4696(G_h01_94C2, G_h01_94C4, 88, 34, 22);
        F_h11_583A(G_h01_94C2, G_h01_94C4, 88, 34, OF_PLAYER);
    }
}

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
extern long G_h01_46CE;
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3C0E();
extern int F_h00_3BD2();
extern int F_h00_3674();
extern long F_h00_86DC();
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Level {
    int length;
    char *text;
};
extern int G_h01_7A94;
extern int G_h01_12FE;
extern struct Level *G_h01_7A96;
extern char G_h01_7A9A[4000];
extern int G_h01_8A3A;
extern int G_h01_8A3E;
extern int G_h01_8A40;
extern int G_h01_8A42;
extern int G_h01_8A3C;
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;
extern struct Sprite *G_h01_9F5A;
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
extern struct Step G_h01_94EC[10];
extern struct Step G_h01_958C[10];
extern struct Step G_h01_962C[8];
extern struct Step G_h01_96AC[8];
extern struct Step G_h01_972C[3];
extern struct Step G_h01_975C[3];
extern struct Step G_h01_978C[7];
extern struct Step G_h01_97FC[7];
extern struct Step G_h01_986C[5];
extern struct Step G_h01_98BC[9];
extern struct Step G_h01_99DC[2];
extern struct Step G_h01_99FC[2];
extern struct Step G_h01_9ABC[3];
extern struct Step G_h01_9AEC[1];
extern struct Step G_h01_9A1C[5];
extern struct Step G_h01_9A6C[5];
extern struct Step G_h01_9AFC[5];
extern struct Step G_h01_9B4C[7];
extern struct Step G_h01_9BBC[7];
extern struct Step G_h01_9C2C[6];
extern long G_h01_9FA6;

/* Loads the level, once. The steps of the player's and the platforms' animations are written out here. */
F_h11_15C8(is_first)
int is_first;
{
    int i;

    G_h01_8A3E = 0;
    G_h01_8A40 = 0;
    G_h01_8A42 = 0;
    G_h01_8A3C = 3;
    G_h01_12FE = 0;
    if (is_first) {
        G_h01_9FA6 = G_h01_46DA;
        F_h00_0FDE(2);
        G_h01_46DA = F_h00_86DC("DT2:jg.arc", 1005L);
        F_h00_2816(G_h01_46DA);
        if (G_h01_7A94 == 0)
            G_h01_7A96 = F_h00_291E(1, 0L);
        else if (G_h01_7A94 == 1)
            G_h01_7A96 = F_h00_291E(2, 0L);
        else
            G_h01_7A96 = F_h00_291E(3, 0L);
        G_h01_8A3A = G_h01_7A96->length;
        if (G_h01_8A3A > 4000)
            F_h00_3674(2212);
        for (i = 0; i < G_h01_8A3A; i++)
            G_h01_7A9A[i] = G_h01_7A96->text[i];
        F_h00_3C0E(G_h01_7A96);
        F_h11_20F2(G_h01_7A9A);
        F_h11_6080(G_h01_7A9A);
        F_h11_506A(G_h01_7A9A);
        F_h11_67B0(G_h01_7A9A);
        F_h11_6A44(G_h01_7A9A);
        F_h11_2C96(G_h01_7A9A);
        F_h11_7194(G_h01_7A9A);
        F_h11_3926(G_h01_7A9A);
        F_h00_291E(4, G_h01_46CE);
        G_h01_9F5A = F_h00_291E(7, 0L);
        F_h11_49EA();
        F_h00_3BD2(G_h01_9F5A);
        G_h01_9F8E = F_h00_291E(0, 0L);
        G_h01_9F4E = F_h00_291E(5, 0L);
        G_h01_9F52 = F_h00_291E(6, 0L);
        G_h01_9F56 = F_h00_291E(17, 0L);
        G_h01_9F5E = F_h00_291E(8, 0L);
        G_h01_9F62 = F_h00_291E(9, 0L);
        G_h01_9F6A = F_h00_291E(11, 0L);
        G_h01_9F82 = F_h00_291E(12, 0L);
        G_h01_9F7E = F_h00_291E(13, 0L);
        G_h01_9F6E = F_h00_291E(14, 0L);
        G_h01_9F66 = F_h00_291E(10, 0L);
        G_h01_9F76 = F_h00_291E(15, 0L);
        G_h01_9F8A = F_h00_291E(16, 0L);
        G_h01_9F9E = F_h00_291E(18, 0L);
        G_h01_9FA2 = F_h00_291E(19, 0L);
        G_h01_9FA2->frame = 0;
        G_h01_9F92 = F_h00_291E(20, 0L);
        G_h01_9F96 = F_h00_291E(21, 0L);
        G_h01_9F9A = F_h00_291E(22, 0L);
        G_h01_9F96->x = 8;
        G_h01_9F96->y = 178;
        G_h01_9F96->frame = 0;
        G_h01_9F9A->x = 40;
        G_h01_9F9A->y = 177;
        G_h01_9F9A->frame = 0;
        for (i = 0; i < 5; i++) {
            G_h01_986C[i].sprite = G_h01_9F4E;
        }
        G_h01_986C[0].frame = 20;
        G_h01_986C[1].frame = 24;
        for (i = 0; i < 10; i++) {
            G_h01_94EC[i].sprite = G_h01_9F4E;
        }
        G_h01_94EC[0].sprite = G_h01_9F4E;
        G_h01_94EC[0].frame = 0;
        G_h01_94EC[0].x = 16;
        G_h01_94EC[1].frame = 1;
        G_h01_94EC[2].frame = 2;
        G_h01_94EC[3].frame = 3;
        G_h01_94EC[4].frame = 4;
        G_h01_94EC[5].frame = 5;
        G_h01_94EC[5].x = 16;
        G_h01_94EC[6].frame = 6;
        G_h01_94EC[7].frame = 7;
        G_h01_94EC[8].frame = 8;
        G_h01_94EC[9].frame = 9;
        for (i = 0; i < 10; i++) {
            G_h01_958C[i].sprite = G_h01_9F4E;
        }
        G_h01_958C[0].sprite = G_h01_9F4E;
        G_h01_958C[0].frame = 10;
        G_h01_958C[0].x = -16;
        G_h01_958C[1].frame = 11;
        G_h01_958C[2].frame = 12;
        G_h01_958C[3].frame = 13;
        G_h01_958C[4].frame = 14;
        G_h01_958C[5].frame = 15;
        G_h01_958C[5].x = -16;
        G_h01_958C[6].frame = 16;
        G_h01_958C[7].frame = 17;
        G_h01_958C[8].frame = 18;
        G_h01_958C[9].frame = 19;
        for (i = 0; i < 8; i++) {
            G_h01_962C[i].sprite = G_h01_9F4E;
        }
        G_h01_962C[0].frame = 21;
        G_h01_962C[0].x = 10;
        G_h01_962C[0].y = 0;
        G_h01_962C[1].frame = 20;
        G_h01_962C[1].x = 2;
        G_h01_962C[1].y = -12;
        G_h01_962C[2].frame = 7;
        G_h01_962C[2].x = 2;
        G_h01_962C[2].y = 12;
        G_h01_962C[2].sprite = G_h01_9F56;
        G_h01_962C[3].frame = 7;
        G_h01_962C[3].x = 2;
        G_h01_962C[3].y = 8;
        G_h01_962C[3].sprite = G_h01_9F56;
        G_h01_962C[4].frame = 7;
        G_h01_962C[4].x = 2;
        G_h01_962C[4].y = 10;
        G_h01_962C[4].sprite = G_h01_9F56;
        G_h01_962C[5].frame = 7;
        G_h01_962C[5].x = 2;
        G_h01_962C[5].y = 14;
        G_h01_962C[5].sprite = G_h01_9F56;
        G_h01_962C[6].frame = 21;
        G_h01_962C[6].x = 10;
        G_h01_962C[6].y = 0;
        G_h01_962C[7].frame = 20;
        G_h01_962C[7].x = -10;
        G_h01_962C[7].y = 0;
        for (i = 0; i < 8; i++) {
            G_h01_96AC[i].sprite = G_h01_9F4E;
        }
        G_h01_96AC[0].frame = 25;
        G_h01_96AC[0].x = -10;
        G_h01_96AC[0].y = 0;
        G_h01_96AC[1].frame = 24;
        G_h01_96AC[1].x = -2;
        G_h01_96AC[1].y = -12;
        G_h01_96AC[2].frame = 3;
        G_h01_96AC[2].x = -2;
        G_h01_96AC[2].y = 12;
        G_h01_96AC[2].sprite = G_h01_9F56;
        G_h01_96AC[3].frame = 3;
        G_h01_96AC[3].x = -2;
        G_h01_96AC[3].y = 8;
        G_h01_96AC[3].sprite = G_h01_9F56;
        G_h01_96AC[4].frame = 3;
        G_h01_96AC[4].x = -2;
        G_h01_96AC[4].y = 10;
        G_h01_96AC[4].sprite = G_h01_9F56;
        G_h01_96AC[5].frame = 3;
        G_h01_96AC[5].x = -2;
        G_h01_96AC[5].y = 14;
        G_h01_96AC[5].sprite = G_h01_9F56;
        G_h01_96AC[6].frame = 25;
        G_h01_96AC[6].x = -10;
        G_h01_96AC[6].y = 0;
        G_h01_96AC[7].frame = 24;
        G_h01_96AC[7].x = 10;
        G_h01_96AC[7].y = 0;
        for (i = 0; i < 3; i++) {
            G_h01_972C[i].sprite = G_h01_9F4E;
            G_h01_975C[i].sprite = G_h01_9F4E;
        }
        G_h01_972C[0].frame = 21;
        G_h01_972C[0].x = 16;
        G_h01_972C[1].frame = 22;
        G_h01_972C[1].x = 0;
        G_h01_972C[1].duration = 7;
        G_h01_972C[2].frame = 20;
        G_h01_972C[2].x = -16;
        G_h01_975C[0].frame = 25;
        G_h01_975C[0].x = -16;
        G_h01_975C[1].frame = 26;
        G_h01_975C[1].x = 0;
        G_h01_975C[1].duration = 7;
        G_h01_975C[2].frame = 24;
        G_h01_975C[2].x = 16;
        for (i = 0; i < 7; i++) {
            G_h01_978C[i].sprite = G_h01_9F52;
        }
        G_h01_978C[0].frame = 4;
        G_h01_978C[0].y = -8;
        G_h01_978C[1].frame = 5;
        G_h01_978C[1].y = -12;
        G_h01_978C[2].frame = 6;
        G_h01_978C[2].y = -8;
        G_h01_978C[3].frame = 7;
        G_h01_978C[3].y = -6;
        G_h01_978C[4].frame = 8;
        G_h01_978C[4].y = 0;
        G_h01_978C[5].frame = 7;
        G_h01_978C[5].y = 0;
        G_h01_978C[6].frame = 4;
        G_h01_978C[6].y = -21;
        for (i = 0; i < 7; i++) {
            G_h01_97FC[i].sprite = G_h01_9F52;
        }
        G_h01_97FC[0].frame = 4;
        G_h01_97FC[0].y = 3;
        G_h01_97FC[1].frame = 7;
        G_h01_97FC[1].y = 14;
        G_h01_97FC[2].frame = 8;
        G_h01_97FC[2].y = 0;
        G_h01_97FC[3].frame = 7;
        G_h01_97FC[3].y = 0;
        G_h01_97FC[4].frame = 6;
        G_h01_97FC[4].y = 6;
        G_h01_97FC[5].frame = 5;
        G_h01_97FC[5].y = 10;
        G_h01_97FC[6].frame = 4;
        G_h01_97FC[6].y = 6;
        for (i = 0; i < 7; i++) {
            G_h01_9B4C[i].sprite = G_h01_9F52;
        }
        G_h01_9B4C[0].frame = 4;
        G_h01_9B4C[0].y = -7;
        G_h01_9B4C[1].frame = 5;
        G_h01_9B4C[1].y = 3;
        G_h01_9B4C[2].frame = 6;
        G_h01_9B4C[2].y = -7;
        G_h01_9B4C[3].frame = 7;
        G_h01_9B4C[3].y = -6;
        G_h01_9B4C[4].frame = 8;
        G_h01_9B4C[4].y = 0;
        G_h01_9B4C[5].frame = 7;
        G_h01_9B4C[5].y = 0;
        G_h01_9B4C[6].frame = 4;
        G_h01_9B4C[6].y = -22;
        for (i = 0; i < 7; i++) {
            G_h01_9BBC[i].sprite = G_h01_9F52;
        }
        G_h01_9BBC[0].frame = 4;
        G_h01_9BBC[0].y = -7;
        G_h01_9BBC[1].frame = 7;
        G_h01_9BBC[1].y = 23;
        G_h01_9BBC[2].frame = 8;
        G_h01_9BBC[2].y = 0;
        G_h01_9BBC[3].frame = 7;
        G_h01_9BBC[3].y = 0;
        G_h01_9BBC[4].frame = 6;
        G_h01_9BBC[4].y = 6;
        G_h01_9BBC[5].frame = 5;
        G_h01_9BBC[5].y = 8;
        G_h01_9BBC[6].frame = 4;
        G_h01_9BBC[6].y = -4;
        for (i = 0; i < 9; i++) {
            G_h01_98BC[i].sprite = G_h01_9F56;
        }
        G_h01_98BC[0].frame = 4;
        G_h01_98BC[1].frame = 5;
        G_h01_98BC[2].frame = 0;
        G_h01_98BC[2].sprite = G_h01_9F52;
        G_h01_98BC[2].x = 5;
        G_h01_98BC[2].y = -14;
        G_h01_98BC[3].frame = 0;
        G_h01_98BC[3].sprite = G_h01_9F52;
        G_h01_98BC[3].x = 5;
        G_h01_98BC[3].y = -12;
        G_h01_98BC[4].frame = 0;
        G_h01_98BC[4].sprite = G_h01_9F52;
        G_h01_98BC[4].x = 5;
        G_h01_98BC[4].y = -10;
        G_h01_98BC[5].frame = 7;
        G_h01_98BC[5].x = 5;
        G_h01_98BC[5].y = -8;
        G_h01_98BC[6].frame = 7;
        G_h01_98BC[6].x = 5;
        G_h01_98BC[6].y = 2;
        G_h01_98BC[7].frame = 6;
        G_h01_98BC[7].x = 13;
        G_h01_98BC[7].y = 3;
        G_h01_98BC[8].frame = 20;
        G_h01_98BC[8].sprite = G_h01_9F4E;
        G_h01_98BC[8].x = -10;
        G_h01_98BC[8].y = 4;
        G_h01_9AEC[0].sprite = G_h01_9F52;
        G_h01_9AEC[0].frame = 9;
        G_h01_9AEC[0].duration = 5;
        G_h01_99DC[0].sprite = G_h01_9F56;
        G_h01_99DC[0].frame = 5;
        G_h01_99DC[1].sprite = G_h01_9F52;
        G_h01_99DC[1].frame = 0;
        G_h01_99DC[1].x = 4;
        G_h01_99DC[1].y = -7;
        G_h01_99FC[0].sprite = G_h01_9F56;
        G_h01_99FC[0].frame = 1;
        G_h01_99FC[1].sprite = G_h01_9F52;
        G_h01_99FC[1].frame = 2;
        G_h01_99FC[1].x = -4;
        G_h01_99FC[1].y = -7;
        for (i = 0; i < 5; i++) {
            G_h01_9A6C[i].sprite = G_h01_9F4E;
        }
        G_h01_9A6C[0].frame = 21;
        G_h01_9A6C[0].x = 14;
        G_h01_9A6C[1].frame = 4;
        G_h01_9A6C[1].x = -8;
        G_h01_9A6C[1].sprite = G_h01_9F56;
        G_h01_9A6C[2].frame = 7;
        G_h01_9A6C[2].duration = 8;
        G_h01_9A6C[2].y = -24;
        G_h01_9A6C[2].x = -8;
        G_h01_9A6C[2].sprite = G_h01_9F56;
        G_h01_9A6C[3].frame = 4;
        G_h01_9A6C[3].x = 8;
        G_h01_9A6C[3].y = 24;
        G_h01_9A6C[3].sprite = G_h01_9F56;
        G_h01_9A6C[4].frame = 21;
        G_h01_9A6C[4].x = 8;
        for (i = 0; i < 5; i++) {
            G_h01_9A1C[i].sprite = G_h01_9F4E;
        }
        G_h01_9A1C[0].frame = 25;
        G_h01_9A1C[0].x = -14;
        G_h01_9A1C[1].frame = 0;
        G_h01_9A1C[1].x = 8;
        G_h01_9A1C[1].sprite = G_h01_9F56;
        G_h01_9A1C[2].frame = 3;
        G_h01_9A1C[2].duration = 8;
        G_h01_9A1C[2].y = -24;
        G_h01_9A1C[2].x = 6;
        G_h01_9A1C[2].sprite = G_h01_9F56;
        G_h01_9A1C[3].frame = 0;
        G_h01_9A1C[3].x = -6;
        G_h01_9A1C[3].y = 24;
        G_h01_9A1C[3].sprite = G_h01_9F56;
        G_h01_9A1C[4].frame = 25;
        G_h01_9A1C[4].x = -8;
        for (i = 0; i < 3; i++) {
            G_h01_9ABC[i].sprite = G_h01_9F52;
        }
        G_h01_9ABC[0].frame = 4;
        G_h01_9ABC[0].y = -8;
        G_h01_9ABC[1].frame = 5;
        G_h01_9ABC[2].frame = 4;
        for (i = 0; i < 5; i++) {
            G_h01_9AFC[i].sprite = G_h01_9F8E;
            G_h01_9AFC[i].duration = 3;
        }
        G_h01_9AFC[0].frame = 0;
        G_h01_9AFC[0].x = -23;
        G_h01_9AFC[1].frame = 1;
        G_h01_9AFC[2].frame = 2;
        G_h01_9AFC[3].frame = 3;
        G_h01_9AFC[4].frame = 4;
        for (i = 0; i < 6; i++) {
            G_h01_9C2C[i].sprite = G_h01_9F62;
            G_h01_9C2C[i].y = -6;
        }
        G_h01_9C2C[0].frame = 0;
        G_h01_9C2C[0].tilt = 0;
        G_h01_9C2C[0].duration = 1;
        G_h01_9C2C[1].frame = 1;
        G_h01_9C2C[1].tilt = 10;
        G_h01_9C2C[1].duration = 1;
        G_h01_9C2C[2].frame = 2;
        G_h01_9C2C[2].duration = 4;
        G_h01_9C2C[2].tilt = 23;
        G_h01_9C2C[3].frame = 1;
        G_h01_9C2C[3].duration = 1;
        G_h01_9C2C[3].tilt = 10;
        G_h01_9C2C[4].frame = 0;
        G_h01_9C2C[4].tilt = 0;
        G_h01_9C2C[4].duration = 1;
        G_h01_9C2C[5].frame = 3;
        G_h01_9C2C[5].duration = 3;
        G_h01_9C2C[5].tilt = -4;
    }
}

extern int F_h00_3674();
extern int F_h00_704E();
extern int G_h01_7A94;
extern long F_h00_75D8();

/* "C": the number of the level. */
F_h11_20AE(text)
char *text;
{
    char *line;

    line = F_h00_75D8(text, 'C');
    if (F_h00_704E(line, "C %d", &G_h01_7A94) < 1)
        F_h00_3674(44);
}

extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern struct ScreenPart G_h01_8A66[13];
extern long F_h00_75D8();

/* "L": what stands in each part of the world. */
F_h11_20F2(text)
char *text;
{
    char *line;
    int rows;
    struct ScreenPart *part;

    line = F_h00_75D8(text, 'L');
    if (F_h00_704E(line, "L %d", &rows) < 1)
        F_h00_3674(55);
    NEXT_LINE(line);
    for (part = G_h01_8A66; part - G_h01_8A66 < rows; part++) {
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d\n",
                   &part->platform, &part->twig, &part->vine,
                   &part->second_vine, &part->snake, &part->monkey,
                   &part->treasure) != 7)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(67);
    next_row:
        ;
    }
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
extern char G_h01_46E0;
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
extern int G_h01_9FCC;
extern int G_h01_9F4C;
extern int G_h01_9FC0;
extern int G_h01_9FC2;
extern struct Sprite *G_h01_9F9E;
extern struct Step G_h01_9F0C[4];

/* The bird comes when the player stands still too long. */
F_h11_21F8()
{
    int i;

    for (i = 0; i < 4; i++)
        G_h01_9F0C[i].sprite = G_h01_9F9E;
    G_h01_9F0C[0].frame = 0;
    G_h01_9F0C[1].frame = 1;
    G_h01_9F0C[2].frame = 2;
    G_h01_9F0C[3].frame = 1;
    G_h01_9FCC = 0;
    G_h01_9FC0 = 0;
    G_h01_9FC2 = 0;
    switch (G_h01_46E0) {
    case 0:
        G_h01_9F4C = 350;
        break;
    case 1:
        G_h01_9F4C = 200;
        break;
    case 2:
        G_h01_9F4C = 100;
        break;
    }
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
#define FALL 2
#define SPLASH 6
#define REACH_UP 19
#define BITTEN 45
#define OF_BIRD 12
#define BIRD_ANIMATION 33
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern int G_h01_8A3E;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern int G_h01_94B8;
extern struct Animation G_h01_9FAA;
extern int G_h01_9FCC;
extern int G_h01_9F4C;
extern int G_h01_9FC0;
extern int G_h01_9FC2;
extern int G_h01_9FC4;
extern int G_h01_9FC6;
extern int G_h01_9FC8;
extern int G_h01_9FCA;

/* It flies in from the right at the height of the player and throws him off his branch. */
F_h11_2272()
{
    int x;
    int y;

    switch (G_h01_9FCC) {
    case 0:
        if (G_h01_94B8 > G_h01_9F4C) {
            G_h01_9FCC = 1;
            G_h01_9FC0 = G_h01_8A3E + 318;
            G_h01_9FC2 = G_h01_94C0 + 12;
            G_h01_9FC4 = G_h01_9FC0;
            G_h01_9FC6 = G_h01_9FC2;
            G_h01_9FC8 = G_h01_9FC4;
            G_h01_9FCA = G_h01_9FC6;
            F_h11_2430(OF_BIRD);
            F_h11_41F6(BIRD_ANIMATION, &G_h01_9FAA, G_h01_9FCC, G_h01_9FC0,
                                        G_h01_9FC2);
        }
        break;

    case 1:
        x = PLAYER_MIDDLE_X;
        y = G_h01_94C0 + 16;
        switch (G_h01_94AE) {
        case REACH_UP:
            y += 8;
            break;
        case SPLASH:
            x += 16;
            y += 8;
            break;
        }

        if (F_h11_262E(x - 4, y - 6, x + 4, y + 6, G_h01_9FC0 + 8, G_h01_9FC2 + 8, G_h01_9FC0 + 18,
                                 G_h01_9FC2 + 20) &&
            G_h01_94AE != FALL && G_h01_94AE != BITTEN) {
            if (G_h01_94B6) {
                F_h11_407C(G_h01_94D4);
                G_h01_94B6 = 0;
            }
            G_h01_94AE = FALL;
            F_h11_4B0C(FALL);
        }

        if (G_h01_9FC0 + 32 < G_h01_8A3E) {
            G_h01_9FCC = 0;
            G_h01_94B8 = 0;
        } else {
            G_h01_9FC0 -= 4;
            F_h11_4474(BIRD_ANIMATION, &G_h01_9FAA);
        }
        F_h11_2430(OF_BIRD);
        break;
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern struct Animation G_h01_9FAA;
extern int G_h01_9FCC;
extern int G_h01_9FC0;
extern int G_h01_9FC2;
extern int G_h01_9FC4;
extern int G_h01_9FC6;
extern int G_h01_9FC8;
extern int G_h01_9FCA;

F_h11_23F4()
{
    if (G_h01_9FCC) {
        G_h01_9FAA.x = G_h01_9FC0;
        G_h01_9FAA.y = G_h01_9FC2;
        F_h11_4610(&G_h01_9FAA);
    }
    G_h01_9FC8 = G_h01_9FC4;
    G_h01_9FCA = G_h01_9FC6;
    G_h01_9FC4 = G_h01_9FC0;
    G_h01_9FC6 = G_h01_9FC2;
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
#define OF_BIRD 12
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern struct Animation G_h01_9FAA;
extern int G_h01_9FC8;
extern int G_h01_9FCA;

F_h11_2430(who)
int who;
{
    G_h01_9FAA.draws = 2;
    if (who == OF_BIRD)
        F_h11_4696(G_h01_9FC8, G_h01_9FCA, 40, 32, 33);
    F_h11_247C(OF_BIRD, G_h01_9FC8, G_h01_9FCA, 40, 32);
}

#define PART_WIDTH 104
#define X_OF(place) ((int *)&place)[0]
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern struct ScreenPart G_h01_8A66[13];

/* Everything in the parts a moving thing covered has to be drawn again. The callers pass y and a height
 * too: this function takes x and y as one long and uses only the x. */
F_h11_247C(who, place, width)
int who, width;
long place;
{
    struct ScreenPart *part, *last;

    if (X_OF(place) < 0)
        X_OF(place) = 0;
    part = &G_h01_8A66[X_OF(place) / PART_WIDTH];
    last = &G_h01_8A66[(X_OF(place) + width) / PART_WIDTH];
    for (; part <= last; part++) {
        if (part->platform)
            F_h11_5C42(part->platform, who);
        if (part->twig)
            F_h11_54F8(part->twig, who);
        if (part->monkey)
            F_h11_2E26(part->monkey, who);
        if (part->snake)
            F_h11_66FE(part->snake, who);
        if (part->treasure)
            F_h11_717A(part->treasure, who);
    }
}


long F_h11_2562(x1, y1, x2, y2)
int x1, y1, x2, y2;
{
    long dx, dy;

    dx = (x1 - x2 < 0) ? -(x1 - x2) : x1 - x2;
    dy = (y1 - y2 < 0) ? -(y1 - y2) : y1 - y2;
    return dx * dx + dy * dy;
}


F_h11_25D6(low, value, high)
int low, value, high;
{
    return value >= low && value <= high;
}


F_h11_25F8(left, top, x, y, right, bottom)
int left, top, x, y, right, bottom;
{
    return F_h11_25D6(left, x, right) && F_h11_25D6(top, y, bottom);
}


F_h11_262E(left, top, right, bottom, other_left, other_top, other_right, other_bottom)
int left, top, right, bottom, other_left, other_top, other_right, other_bottom;
{
    return other_right >= left && other_left <= right && other_bottom >= top && other_top <= bottom;
}

#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();

F_h11_2664(x, y, width, height, pen)
int x, y, width, height;
char pen;
{
    *G_h01_5370 = pen;
    DRAW_LINE(x, y, x + width, y);
    DRAW_LINE(x, y + height, x + width, y + height);
    DRAW_LINE(x, y, x, y + height);
    DRAW_LINE(x + width, y, x + width, y + height);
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
#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern char G_h01_46E1;
extern long G_h01_46E6;
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_34E0();
extern int F_h00_09C0();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define SPLASH 6
#define PLAY_HEIGHT 176
extern int G_h01_94AC;
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94C0;
extern struct Sprite *G_h01_9F92;
extern struct Sprite *G_h01_9F96;
extern struct Sprite *G_h01_9F9A;
extern int F_h00_8B76();

/* Below the world: the day, the money and a cap for each attempt left. A splash reaches into it. */
void F_h11_27CC()
{
    char saved_pen;
    int i;
    int top;
    int is_touched;

    top = PLAY_HEIGHT;
    is_touched = 0;
    saved_pen = *G_h01_5370;
    if (G_h01_94AE == SPLASH || F_h11_25D6(top, G_h01_94C0 + 32, PLAY_HEIGHT))
        is_touched = 1;
    if (is_touched || G_h01_8A3C) {
        *G_h01_5370 = 0;
        F_h00_8B88(G_h01_46CA, (long)*G_h01_5370);
        F_h00_8B76(G_h01_46CA, 0L, (long)top, 319L, 199L);
        *G_h01_5370 = 17;
        DRAW_LINE(319, top, 319, 199);
        DRAW_LINE(0, 199, 319, 199);
        DRAW_LINE(0, top, 0, 199);
        F_h00_34E0(G_h01_9F96);
        F_h00_34E0(G_h01_9F9A);
        G_h01_9F92->frame = 2;
        G_h01_9F92->x = 216;
        G_h01_9F92->y = 186;
        i = 0;
        for (; i <= 3 - G_h01_94AC; ++i) {
            F_h00_34E0(G_h01_9F92);
            G_h01_9F92->frame--;
            G_h01_9F92->x += 32;
        }
        F_h00_09C0(174, 181, G_h01_46E6, 1, 0, 1);
        if (G_h01_46E1 < 10)
            F_h00_09C0(18, 185, (long)G_h01_46E1, 0, 0, 0);
        else
            F_h00_09C0(14, 185, (long)G_h01_46E1, 0, 0, 0);
    }
    *G_h01_5370 = 17;
    DRAW_LINE(0, top, 319, top);
    *G_h01_5370 = saved_pen;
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
extern char G_h01_46E0;
#define MONKEY_IS_AWAY 14
#define OF_MONKEY 2
#define OF_MONKEY_BACKGROUND 7
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];
extern int G_h01_34E8;
extern int G_h01_131A[3];
extern struct Sprite *G_h01_9F6A;
extern struct Step G_h01_9D2C[2];
extern struct Step G_h01_9D4C[2];
extern struct Step G_h01_9D6C[3];
extern struct Step G_h01_9D9C[12];
extern struct Step G_h01_9E5C[5];

/* The later steps of a throw and of a laugh have other durations; the first ones keep what the memory held. */
F_h11_2A3A()
{
    int i;
    struct Monkey *monkey;

    for (i = 0; i < 2; i++) {
        G_h01_9D4C[i].sprite = G_h01_9F6A;
        G_h01_9D2C[i].sprite = G_h01_9F6A;
    }
    G_h01_9D4C[0].frame = 0;
    G_h01_9D4C[0].y = 0;
    G_h01_9D4C[1].frame = 1;
    G_h01_9D4C[1].y = 12;
    G_h01_9D2C[0].frame = 0;
    G_h01_9D2C[1].frame = 1;
    G_h01_9D2C[1].y = 12;
    for (i = 0; i < 3; i++)
        G_h01_9D6C[i].sprite = G_h01_9F6A;
    G_h01_9D6C[0].frame = 2;
    G_h01_9D6C[0].duration = 5;
    G_h01_9D6C[1].frame = 3;
    G_h01_9D6C[1].duration = 128;
    G_h01_9D6C[2].frame = 1;
    for (i = 0; i < 12; i++)
        G_h01_9D9C[i].sprite = G_h01_9F6A;
    G_h01_9D9C[0].frame = 4;
    G_h01_9D9C[1].frame = 5;
    G_h01_9D9C[1].duration = 2;
    G_h01_9D9C[2].frame = 4;
    G_h01_9D9C[3].frame = 5;
    G_h01_9D9C[3].duration = 2;
    G_h01_9D9C[4].frame = 4;
    G_h01_9D9C[5].frame = 5;
    G_h01_9D9C[5].duration = 2;
    G_h01_9D9C[6].frame = 4;
    G_h01_9D9C[7].frame = 5;
    G_h01_9D9C[7].duration = 2;
    G_h01_9D9C[8].frame = 4;
    G_h01_9D9C[9].frame = 5;
    G_h01_9D9C[9].duration = 2;
    G_h01_9D9C[10].frame = 4;
    G_h01_9D9C[11].frame = 5;
    G_h01_9D9C[11].duration = 2;
    for (i = 0; i < 5; i++)
        G_h01_9E5C[i].sprite = G_h01_9F6A;
    G_h01_9E5C[0].frame = 6;
    G_h01_9E5C[0].duration = 3;
    G_h01_9E5C[1].frame = 7;
    G_h01_9E5C[1].duration = 0;
    G_h01_9E5C[2].frame = 7;
    G_h01_9E5C[2].duration = 0;
    G_h01_9E5C[3].frame = 7;
    G_h01_9E5C[3].duration = 64;
    G_h01_9E5C[4].frame = 6;
    G_h01_9E5C[4].duration = 3;
    switch (G_h01_46E0) {
    case 0:
        G_h01_34E8 = 6;
        break;
    case 1:
        G_h01_131A[0] = 50;
        G_h01_131A[1] = 75;
        G_h01_131A[2] = 75;
        G_h01_34E8 = 3;
        break;
    case 2:
        G_h01_131A[0] = 75;
        G_h01_131A[1] = 75;
        G_h01_131A[2] = 85;
        G_h01_34E8 = 2;
        break;
    }
    for (i = 0; i < 6; i++) {
        monkey = &G_h01_9FCE[i];
        monkey->x = monkey->home_x;
        monkey->state = MONKEY_IS_AWAY;
        monkey->coconut_flies = 0;
        monkey->countdown = G_h01_34E8;
        F_h11_2E26(i, OF_MONKEY_BACKGROUND);
        F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_IS_AWAY, monkey->x, monkey->y);
    }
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
extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];
extern long F_h00_75D8();

/* "M": the monkeys. */
F_h11_2C96(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Monkey *monkey;

    line = F_h00_75D8(text, 'M');
    F_h00_704E(line, "M %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d ", &number) < 1) {
            F_h00_3674(901);
            goto next_row;
        }
        monkey = &G_h01_9FCE[number];
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d\n",
                   &monkey->tiles[0], &monkey->tiles[1], &monkey->tiles[2], &monkey->x,
                   &monkey->y, &monkey->climbs) != 6)
            goto bad_row;
        monkey->home_x = monkey->x;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(902);
    next_row:
        ;
    }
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
#define MONKEY_IS_AWAY 14
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];

F_h11_2DBA(number)
int number;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->state != MONKEY_IS_AWAY)
        F_h11_4610(&monkey->animation);
    monkey->previous_x = monkey->drawn_x;
    monkey->previous_y = monkey->drawn_y;
    monkey->drawn_y = monkey->y;
    monkey->drawn_x = monkey->x;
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
#define OF_MONKEY_BACKGROUND 7
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];

F_h11_2E26(number, who)
int number;
int who;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    monkey->animation.draws = 2;
    if (monkey->animation.redrawn_by == 0 || who == OF_MONKEY_BACKGROUND)
        monkey->animation.redrawn_by = who;
    if (who == OF_MONKEY_BACKGROUND) {
        F_h11_4696(monkey->previous_x, monkey->previous_y, 64, 74, number + 1);
        if (monkey->tiles[0])
            F_h11_5962(monkey->tiles[0], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[1])
            F_h11_5962(monkey->tiles[1], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[2])
            F_h11_5962(monkey->tiles[2], OF_MONKEY_BACKGROUND);
    }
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
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define MONKEY_CLIMBS_UP 11
#define MONKEY_CLIMBS_DOWN 12
#define MONKEY_WAITS 13
#define MONKEY_IS_AWAY 14
#define MONKEY_THROWS 15
#define MONKEY_IS_ABOVE 16
#define MONKEY_THROWS_DOWN 17
#define MONKEY_LAUGHS 18
#define OF_MONKEY 2
#define OF_MONKEY_BACKGROUND 7
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern int G_h01_8A3C;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern struct Monkey G_h01_9FCE[6];
extern int G_h01_34E8;
extern int G_h01_34EA;
extern int G_h01_131A[3];
extern int G_h01_7A92;
extern int G_h01_A14E;
extern int G_h01_1320;
extern int F_h11_45EC();

/* One decision of a monkey each few passes: to climb towards the player's height, to throw a coconut
 * along the branches or to let one fall on him. */
F_h11_2EEA(number)
int number;
{
    struct Monkey *monkey;
    int must_be_drawn;
    int is_new_state;
    int is_at_end;

    monkey = &G_h01_9FCE[number];
    must_be_drawn = 0;
    is_new_state = 0;
    is_at_end = F_h11_45EC(&monkey->animation);
    monkey->countdown--;
    must_be_drawn = 1;
    switch (monkey->state) {
    case MONKEY_IS_AWAY:
        if (monkey->countdown == 0) {
            if (monkey->x > G_h01_94BE && monkey->climbs != 0 &&
                (int)F_h00_463E() % 100 < 75) {
                monkey->state = MONKEY_CLIMBS_DOWN;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->x > (PLAYER_MIDDLE_X - 32) &&
                       (int)F_h00_463E() % 100 < 75) {
                monkey->state = MONKEY_IS_ABOVE;
                monkey->y = 8;
                G_h01_34EA = (G_h01_94BE - monkey->x + 12) % 64;
                monkey->x = monkey->home_x + G_h01_34EA;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        }
        break;
    case MONKEY_IS_ABOVE:
        if (monkey->x < (PLAYER_MIDDLE_X - 64)) {
            monkey->state = MONKEY_IS_AWAY;
            monkey->x = monkey->home_x;
            must_be_drawn = 1;
            is_new_state = 1;
        } else if (monkey->coconut_flies == 0 &&
                   (int)F_h00_463E() % 100 < G_h01_131A[2]) {
            monkey->state = MONKEY_THROWS_DOWN;
            G_h01_7A92 = number;
            monkey->coconut_flies = 1;
            monkey->coconut_falls = 3;
            monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 8;
            monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 28;
            must_be_drawn = 1;
            is_new_state = 1;
        }
        break;
    case MONKEY_THROWS_DOWN:
        if (monkey->countdown == 0)
            goto throw_down;
        goto throw_down_done;
    throw_down:
        if (is_at_end) {
            monkey->state = MONKEY_IS_AWAY;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 2)
                F_h00_57D2(96);
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    throw_down_done:
        break;
    case MONKEY_CLIMBS_DOWN:
        if (monkey->countdown == 0)
            goto climb_down;
        goto climb_down_done;
    climb_down:
        if (is_at_end) {
            monkey->y += 12;
            if (monkey->y > 80) {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 28 < G_h01_94C0 + 32) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    climb_down_done:
        break;
    case MONKEY_CLIMBS_UP:
        if (monkey->countdown == 0)
            goto climb_up;
        goto climb_up_done;
    climb_up:
        if (is_at_end) {
            monkey->y -= 12;
            if (monkey->y < 16) {
                monkey->state = MONKEY_IS_AWAY;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 32 > G_h01_94C0 + 32 || monkey->x < G_h01_94BE) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    climb_up_done:
        break;
    case MONKEY_WAITS:
        if (monkey->countdown <= 0) {
            if ((int)F_h00_463E() % 100 < G_h01_131A[0]) {
                if (monkey->coconut_flies == 0 && (PLAYER_MIDDLE_X) <= monkey->x) {
                    monkey->state = MONKEY_THROWS;
                    G_h01_1320 = 1;
                    must_be_drawn = 1;
                    is_new_state = 1;
                    G_h01_7A92 = number;
                    G_h01_A14E = 0;
                    monkey->coconut_flies = 1;
                    monkey->coconut_falls = 0;
                    monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 44;
                    monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 22;
                }
            } else if ((int)F_h00_463E() % 100 < G_h01_131A[1]) {
                if (F_h11_25D6(monkey->x - 32, PLAYER_MIDDLE_X, monkey->x + 32) != 0 ||
                    monkey->x < G_h01_94BE) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 < G_h01_94C0 && monkey->y < 80) {
                    monkey->state = MONKEY_CLIMBS_DOWN;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 > G_h01_94C0 + 32) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                }
            }
        }
        break;
    case MONKEY_THROWS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 1 && G_h01_1320 != 0) {
                F_h00_57D2(96);
                G_h01_1320 = 0;
                F_h11_4474(OF_MONKEY, &monkey->animation);
            } else {
                F_h11_4474(OF_MONKEY, &monkey->animation);
            }
        }
        break;
    case MONKEY_LAUGHS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else
            F_h11_4474(OF_MONKEY, &monkey->animation);
        break;
    }
    if (G_h01_8A3C != 0 || must_be_drawn)
        F_h11_2E26(number, OF_MONKEY_BACKGROUND);
    if (is_new_state)
        F_h11_41F6(OF_MONKEY, &monkey->animation, monkey->state, monkey->x, monkey->y);
    if (monkey->countdown <= 0)
        monkey->countdown = G_h01_34E8;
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
#define MONKEY_WAITS 13
#define MONKEY_IS_ABOVE 16
#define OF_MONKEY 2
#define OF_COCONUT 11
#define PART_WIDTH 104
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern int G_h01_8A3E;
extern struct ScreenPart G_h01_8A66[13];
extern struct Monkey G_h01_9FCE[6];
extern int G_h01_7A92;
extern int G_h01_A14E;

/* A coconut flies left until it leaves the screen, or falls until it reaches the river. */
F_h11_3532(number)
int number;
{
    struct Monkey *monkey;
    int part;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies != 1)
        goto done;
    if (monkey->animation.step == 0)
        goto fall;
    if (monkey->coconut_falls != 0)
        goto fall;
    if (monkey->coconut_x > G_h01_8A3E - 16)
        goto is_on_screen;
    monkey->state = MONKEY_WAITS;
    monkey->coconut_flies = 0;
    G_h01_7A92 = 0;
    F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_WAITS, monkey->x, monkey->y);
    goto moved;
is_on_screen:
    if (monkey->coconut_x < G_h01_8A3E + 320)
        goto fly;
    monkey->coconut_flies = 0;
    goto moved;
fly:
    if (G_h01_A14E)
        goto fly_on;
    G_h01_A14E = 1;
    monkey->coconut_x -= 32;
    goto moved;
fly_on:
    monkey->coconut_x -= 8;
moved:
    goto redraw;
fall:
    if (monkey->coconut_falls != 3)
        goto redraw;
    if (monkey->animation.step <= 2)
        goto redraw;
    monkey->coconut_y += 8;
    if (monkey->coconut_y < 169)
        goto redraw;
    monkey->state = MONKEY_IS_ABOVE;
    monkey->coconut_flies = 0;
    F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_IS_ABOVE, monkey->x, monkey->y);
redraw:
    F_h11_4696(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    F_h11_583A(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, OF_COCONUT);
    part = monkey->coconut_previous_x / PART_WIDTH;
    if (G_h01_8A66[part].twig)
        F_h11_54F8(G_h01_8A66[part].twig, OF_COCONUT);
done:
    ;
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
extern int F_h00_34E0();
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern int G_h01_8A3E;
extern struct Monkey G_h01_9FCE[6];
extern struct Sprite *G_h01_9F6E;

F_h11_36F8(number)
int number;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies) {
        G_h01_9F6E->x = monkey->coconut_x - G_h01_8A3E;
        G_h01_9F6E->y = monkey->coconut_y;
        G_h01_9F6E->frame = 0;
        if (G_h01_9F6E->x > 0)
            if (G_h01_9F6E->y < 154)
                F_h00_34E0(G_h01_9F6E);
        monkey->coconut_previous_x = monkey->coconut_drawn_x;
        monkey->coconut_previous_y = monkey->coconut_drawn_y;
        monkey->coconut_drawn_x = G_h01_9F6E->x + G_h01_8A3E;
        monkey->coconut_drawn_y = G_h01_9F6E->y;
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern struct Monkey G_h01_9FCE[6];

/* Returns 0 when the monkey has no coconut in the air. */
F_h11_37A0(number, x, y)
int number, *x, *y;
{
    struct Monkey *monkey;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies) {
        *x = monkey->coconut_x;
        *y = monkey->coconut_y;
    }
    return monkey->coconut_flies;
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
#define FALL 2
#define MONKEY_LAUGHS 18
#define OF_MONKEY 2
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern struct Monkey G_h01_9FCE[6];

F_h11_37E4(number)
int number;
{
    int x;
    int y;
    struct Monkey *monkey;
    int is_hit;

    x = PLAYER_MIDDLE_X;
    y = G_h01_94C0 + 16;
    monkey = &G_h01_9FCE[number];
    is_hit = 0;
    if (monkey->coconut_flies != 0) {
        is_hit = F_h11_262E(x - 4, y - 6, x + 4, y + 6,
                                      monkey->coconut_x + 4, monkey->coconut_y + 2,
                                      monkey->coconut_x + 8, monkey->coconut_y + 12);
    }
    if (is_hit != 0) {
        if (monkey->coconut_falls == 0) {
            monkey->state = MONKEY_LAUGHS;
            F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_LAUGHS, monkey->x, monkey->y);
        } else if (G_h01_94B6 != 0) {
            F_h11_407C(G_h01_94D4);
            G_h01_94B6 = 0;
        }
        G_h01_94AE = FALL;
        F_h11_4B0C(FALL);
        monkey->coconut_flies = 0;
        F_h11_4696(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    }
    return is_hit;
}

extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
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
extern int G_h01_A152;
extern long F_h00_75D8();

/* "F": what floats in the river. */
F_h11_3926(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Hippo *hippo;

    line = F_h00_75D8(text, 'F');
    F_h00_704E(line, "F %d", &rows);
    G_h01_A152 = rows;
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, " %d ", &number) < 1) {
            F_h00_3674(1021);
            goto next_row;
        }
        hippo = &G_h01_A15E[number];
        if (F_h00_704E(line, "%*d %d %d %d\n",
                   &hippo->kind, &hippo->is_there, &hippo->restlessness) != 3)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(1032);
    next_row:
        ;
    }
}

extern char G_h01_46E0;
extern unsigned int F_h00_463E();
extern int F_h00_3674();
#define OF_HIPPO 6
#define HIPPO 18
#define WATER_RING 17
#define RISING 2
#define SINKING 3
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
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A150;
extern int G_h01_A15A;

/* Everything in the river starts at rest or on the way up, by chance. */
F_h11_3A24()
{
    int i;
    struct Hippo *hippo;

    for (i = 0; i < G_h01_A152; ++i) {
        hippo = &G_h01_A15E[i];
        switch (hippo->kind) {
        case HIPPO:
            hippo->depths = 4;
            hippo->height = 32;
            hippo->width = 80;
            break;
        case WATER_RING:
            hippo->depths = 3;
            hippo->height == 20;    /* The original compares here, it does not set the height. */
            hippo->width = 80;
            break;
        default:
            F_h00_3674(4555);
            break;
        }
        hippo->y = 154 - hippo->height / 4 - 1;
        hippo->drawn_y = hippo->y;
        hippo->previous_y = hippo->drawn_y;
        if ((unsigned)F_h00_463E() % 10 < 5) {
            hippo->depth = 0;
            hippo->movement = SINKING;
        } else {
            hippo->depth = hippo->depths - 1;
            hippo->movement = RISING;
        }
        F_h11_40E0(i, OF_HIPPO);
    }
    G_h01_A15A = 2;
    G_h01_A158 = (unsigned)F_h00_463E() % G_h01_A152;
    switch (G_h01_46E0) {
    case 0:
        G_h01_A150 = 1;
        break;
    case 1:
        G_h01_A150 = 2;
        break;
    case 2:
        G_h01_A150 = 3;
        break;
    }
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
extern int F_h00_34E0();
#define OF_MONKEY_BACKGROUND 7
#define HIPPO 18
#define WATER_RING 17
#define HIPPO_DISTANCE 128
#define LOW_BYTE(value) (((unsigned char *)&value)[1] + 0)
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
extern int G_h01_8A3E;
extern int G_h01_7A92;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A154;
extern struct Sprite *G_h01_9F66;
extern struct Sprite *G_h01_9F8A;

F_h11_3B92()
{
    int screen;
    int first;
    int i;
    int x;
    int y;
    struct Hippo *hippo;
    int hippo_x;
    int hippo_y;

    screen = G_h01_8A3E / HIPPO_DISTANCE;
    first = (G_h01_A158 + screen) % G_h01_A152;
    for (i = 0; i < 4; ++i) {
        hippo = &G_h01_A15E[(first + i) % G_h01_A152];
        if (hippo->is_there == 1) {
            hippo_x = (screen + i - 1) * HIPPO_DISTANCE + G_h01_A154;
            hippo_y = hippo->y;
            if (G_h01_7A92 && F_h11_37A0(G_h01_7A92, &x, &y) &&
                F_h11_25F8(hippo_x, hippo_y - hippo->height, x, y,
                                       hippo->width + hippo_x, hippo->height + hippo_y))
                F_h11_40E0((first + i) % G_h01_A152, OF_MONKEY_BACKGROUND);
            if (hippo->draws > 0 && hippo->depth < hippo->depths) {
                switch (hippo->kind) {
                case HIPPO:
                    G_h01_9F66->frame = LOW_BYTE(hippo->depth);
                    G_h01_9F66->x = hippo_x - G_h01_8A3E;
                    G_h01_9F66->y = hippo_y;
                    if (G_h01_9F66->x < 320)
                        F_h00_34E0(G_h01_9F66);
                    break;
                case WATER_RING:
                    G_h01_9F8A->frame = LOW_BYTE(hippo->depth);
                    G_h01_9F8A->x = hippo_x - G_h01_8A3E;
                    G_h01_9F8A->y = hippo_y;
                    if (G_h01_9F8A->x < 320)
                        F_h00_34E0(G_h01_9F8A);
                    break;
                }
                --hippo->draws;
                if (hippo->draws == 0)
                    hippo->redrawn_by = 0;
            }
            hippo->previous_x = hippo->x;
            hippo->previous_y = hippo->drawn_y;
            hippo->x = hippo_x;
            hippo->drawn_y = hippo_y;
        }
    }
}

extern unsigned int F_h00_463E();
#define OF_HIPPO 6
#define OF_PLAYER 10
#define RISING 2
#define SINKING 3
#define HIPPO_DISTANCE 128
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
extern int G_h01_8A3E;
extern int G_h01_8A42;
extern int G_h01_8A3C;
extern int G_h01_94C0;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A150;
extern int G_h01_A154;
extern int G_h01_A15A;

/* Every second pass the river flows on and each hippo in it may rise or sink a step. */
F_h11_3D9A()
{
    int screen;
    int first;
    struct Hippo *hippo;
    int i;
    int number;

    if (G_h01_8A42)
        G_h01_A15A = 3;
    else if (G_h01_A15A <= 0)
        G_h01_A15A = 2;
    --G_h01_A15A;
    screen = G_h01_8A3E / HIPPO_DISTANCE;
    first = (G_h01_A158 + screen) % G_h01_A152;
    for (i = 0; i < 5; ++i) {
        hippo = &G_h01_A15E[(first + i) % G_h01_A152];
        number = (first + i) % G_h01_A152;
        if (G_h01_A15A == 0) {
            if (hippo->is_there && hippo->x + hippo->width > 1168) {
                if (hippo->depth < hippo->depths)
                    ++hippo->depth;
            } else if (hippo->is_there == 1 &&
                       (unsigned)(F_h00_463E() & 15) < (unsigned)hippo->restlessness) {
                if (hippo->movement == RISING) {
                    if (hippo->depth <= 0 &&
                        (unsigned)(F_h00_463E() & 15) < (unsigned)G_h01_A150)
                        hippo->movement = SINKING;
                    else if (hippo->depth > 0)
                        --hippo->depth;
                } else if (hippo->movement == SINKING) {
                    if (hippo->depth >= hippo->depths &&
                        (unsigned)(F_h00_463E() & 15) < (unsigned)G_h01_A150)
                        hippo->movement = RISING;
                    else if (hippo->depth < hippo->depths)
                        ++hippo->depth;
                }
            }
            F_h11_40E0(number, OF_HIPPO);
        }
        if ((G_h01_94C0 + 16) >> 5 >= 3)
            F_h11_40E0(number, OF_PLAYER);
        else if (G_h01_8A3C)
            F_h11_40E0(number, OF_HIPPO);
    }
    if (G_h01_A15A == 0) {
        G_h01_A154 += 4;
        if (G_h01_A154 >= HIPPO_DISTANCE) {
            G_h01_A154 = 0;
            --G_h01_A158;
            if (G_h01_A158 < 0)
                G_h01_A158 = G_h01_A152 - 1;
        }
    }
}

#define HIPPO_DISTANCE 128
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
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
extern int G_h01_94B0;
extern int G_h01_94BE;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A154;

/* The number of the hippo that carries somebody at x, or -1. */
int F_h11_3F90(x)
int x;
{
    struct Hippo *hippo;
    int screen;
    int number;
    int hippo_x;
    int result;

    result = -1;
    screen = x / HIPPO_DISTANCE + 1;
    if (x % HIPPO_DISTANCE < G_h01_A154)
        --screen;
    hippo_x = (screen - 1) * HIPPO_DISTANCE + G_h01_A154;
    number = (G_h01_A158 + screen) % G_h01_A152;
    hippo = &G_h01_A15E[number];
    if (hippo->is_there == 1 && hippo->depth < hippo->depths)
        if (F_h11_25D6(hippo->depth + hippo_x + 10, PLAYER_MIDDLE_X, hippo->width + hippo_x))
            result = number;
    return result;
}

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

F_h11_405A(number)
int number;
{
    return G_h01_A15E[number].depth == 4;
}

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

F_h11_40E0(number, who)
int number;
int who;
{
    struct Hippo *hippo;

    hippo = &G_h01_A15E[number];
    hippo->draws = 2;
    if (hippo->redrawn_by == 0 || who == OF_HIPPO)
        hippo->redrawn_by = who;
    if (who == OF_HIPPO)
        F_h11_4696(hippo->previous_x, hippo->previous_y, 88, 30, number % 4 + 18);
}

#define SPLASH 6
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
extern int G_h01_94AE;
extern int G_h01_94C0;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern int G_h01_A156;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A15A;

/* The player flows and sinks with his hippo; without it he falls into the water. */
void F_h11_415A(number, x, y)
int number;
int *x;
int *y;
{
    struct Hippo *hippo;
    int hippo_y;

    hippo = &G_h01_A15E[number];
    if (hippo->depth >= hippo->depths || F_h11_3F90(*x) < 0) {
        G_h01_94B6 = 0;
        G_h01_94D4 = 0;
        G_h01_94AE = SPLASH;
        F_h11_4B0C(SPLASH);
    } else if (G_h01_A15A == 0) {
        *x += 4;
        hippo_y = hippo->depth * 2 + hippo->y - 26;
        if (G_h01_A156 == 0)
            G_h01_A156 = G_h01_94C0;
        *y += hippo_y - G_h01_A156;
        G_h01_A156 = hippo_y;
    }
}

#define NO_SOUND 0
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
extern int F_h00_57D2();
extern int F_h00_86A8();
#define MONKEY_CLIMBS_UP 11
#define MONKEY_CLIMBS_DOWN 12
#define MONKEY_WAITS 13
#define MONKEY_THROWS 15
#define MONKEY_IS_ABOVE 16
#define MONKEY_THROWS_DOWN 17
#define MONKEY_LAUGHS 18
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define TWIG_AT_REST 14
#define TWIG_BENT 18
#define TWIG_SNAPS 19
#define SNAKE_WAITS 20
#define SNAKE_BITES 45
#define OF_MONKEY 2
#define OF_SNAKE 8
#define TWIG_ANIMATION 11
#define PLATFORM_ANIMATION 24
#define BIRD_ANIMATION 33
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern struct Step G_h01_9C2C[6];
extern struct Step G_h01_9F0C[4];
extern struct Step G_h01_9CBC[3];
extern struct Step G_h01_9CEC[4];
extern struct Step G_h01_9EAC[6];
extern struct Step G_h01_9D2C[2];
extern struct Step G_h01_9D3C[1];
extern struct Step G_h01_9D4C[2];
extern struct Step G_h01_9D6C[3];
extern struct Step G_h01_9D9C[12];
extern struct Step G_h01_9E5C[5];

/* A monkey that is away has no steps: the record keeps what the animation before it left. */
F_h11_41F6(whose, animation, kind, x, y)
int whose;
struct Animation *animation;
int kind;
int x;
int y;
{
    animation->step = 0;
    animation->kind = kind;
    animation->x = x;
    animation->y = y;
    switch (whose) {
    case BIRD_ANIMATION:
        animation->shown = G_h01_9F0C;
        animation->steps = 4;
        F_h00_57D2(89);
        break;
    case PLATFORM_ANIMATION:
        switch (kind) {
        case PLATFORM_AT_REST:
            animation->steps = 1;
            animation->shown = G_h01_9C2C;
            break;
        case PLATFORM_TILTS:
            animation->steps = 6;
            animation->shown = G_h01_9C2C;
            break;
        }
        break;
    case TWIG_ANIMATION:
        switch (kind) {
        case TWIG_AT_REST:
            animation->steps = 0;
            animation->shown = G_h01_9CEC;
            break;
        case TWIG_BENT:
            animation->steps = 0;
            animation->shown = &G_h01_9CEC[1];
            break;
        case TWIG_SNAPS:
            animation->steps = 3;
            animation->shown = G_h01_9CBC;
            break;
        }
        break;
    case OF_SNAKE:
        switch (kind) {
        case SNAKE_WAITS:
            animation->steps = 1;
            animation->shown = G_h01_9EAC;
            break;
        case SNAKE_BITES:
            animation->steps = 5;
            animation->shown = &G_h01_9EAC[1];
            break;
        }
        break;
    case OF_MONKEY:
        switch (kind) {
        case MONKEY_CLIMBS_DOWN:
            animation->steps = 2;
            animation->shown = G_h01_9D4C;
            break;
        case MONKEY_CLIMBS_UP:
            animation->steps = 2;
            animation->shown = G_h01_9D2C;
            break;
        case MONKEY_THROWS:
            animation->steps = 3;
            animation->shown = G_h01_9D6C;
            break;
        case MONKEY_WAITS:
            animation->steps = 0;
            animation->shown = G_h01_9D3C;
            break;
        case MONKEY_LAUGHS:
            animation->steps = 12;
            animation->shown = G_h01_9D9C;
            F_h00_57D2(NO_SOUND);
            F_h00_86A8(5L);
            F_h00_57D2(97);
            break;
        case MONKEY_THROWS_DOWN:
            animation->steps = 5;
            animation->shown = G_h01_9E5C;
            break;
        case MONKEY_IS_ABOVE:
            animation->steps = 0;
            animation->shown = G_h01_9E5C;
            break;
        }
        break;
    }
    animation->countdown = animation->shown->duration;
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
extern int F_h00_57D2();
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define PLATFORM_ANIMATION 24
#define BIRD_ANIMATION 33
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern struct Step G_h01_9C2C[6];
extern struct Step G_h01_9F0C[4];

/* The bird and the platforms start again after their last step. */
F_h11_4474(whose, animation)
int whose;
struct Animation *animation;
{
    if (animation->countdown > 0)
        animation->countdown--;
    else {
        animation->step++;
        if (animation->step < animation->steps && animation->shown)
            animation->shown++;
        switch (whose) {
        case BIRD_ANIMATION:
            if (animation->kind && animation->step >= animation->steps) {
                animation->step = 0;
                animation->steps = 4;
                animation->shown = G_h01_9F0C;
            }
            break;
        case PLATFORM_ANIMATION:
            switch (animation->kind) {
            case PLATFORM_AT_REST:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 1;
                    animation->shown = G_h01_9C2C;
                }
                break;
            case PLATFORM_TILTS:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 6;
                    animation->shown = G_h01_9C2C;
                    F_h00_57D2(94);
                } else if (animation->step == 3)
                    F_h00_57D2(87);
                break;
            }
            break;
        }
        if (animation->step < animation->steps && animation->shown)
            animation->countdown = animation->shown->duration;
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};

F_h11_45EC(animation)
struct Animation *animation;
{
    return animation->step >= animation->steps - 1;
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
extern int F_h00_34E0();
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern int G_h01_8A3E;

F_h11_4610(animation)
struct Animation *animation;
{
    struct Step *step;
    struct Sprite *sprite;

    step = animation->shown;
    sprite = step->sprite;
    if (animation->draws > 0) {
        sprite->x = animation->x + step->x - G_h01_8A3E;
        sprite->y = animation->y + step->y;
        sprite->frame = (char)step->frame;
        F_h00_34E0(sprite);
        animation->draws--;
        if (animation->draws == 0)
            animation->redrawn_by = 0;
    }
}

#define PLAY_HEIGHT 176
struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern struct Rectangle G_h01_34EC[40];

/* Each thing has its own place in the queue, so a later rectangle of the same thing replaces an earlier
 * one. A rectangle over the right edge is cut 8 pixels too late. */
F_h11_4696(x, y, width, height, place)
int x;
int y;
int width;
int height;
int place;
{
    struct Rectangle *rectangle;

    rectangle = &G_h01_34EC[place];
    if (G_h01_8A3C < 2) {
        x -= G_h01_8A3E;
        if (x < 0) {
            width += x;
            if (width <= 0)
                return;
            x = 0;
        } else {
            if (x >= 320)
                return;
            if (x + width > 320)
                width = 320 - x + 8;
        }
        if (y < 0) {
            height += y;
            if (height <= 0)
                return;
            y = 0;
        } else {
            if (y > PLAY_HEIGHT)
                return;
            if (y + height > PLAY_HEIGHT)
                height = PLAY_HEIGHT - y;
        }
        if (height <= 0)
            return;
        if (width <= 0)
            return;
        rectangle->passes = 2;
        rectangle->x = x;
        rectangle->y = y;
        rectangle->width = width;
        rectangle->height = height;
        rectangle->place = place;
    }
}

extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_8A46();
struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern struct Rectangle G_h01_34EC[40];

F_h11_4790()
{
    struct Rectangle *rectangle;

    for (rectangle = G_h01_34EC; rectangle - G_h01_34EC < 40; rectangle++)
        if (rectangle->passes) {
            rectangle->passes--;
            if (rectangle->width > 0)
                if (rectangle->height > 0)
                    F_h00_8A46(G_h01_46CE, (long)rectangle->x, (long)rectangle->y,
                              G_h01_46D2, (long)rectangle->x, (long)rectangle->y,
                              (long)rectangle->width, (long)rectangle->height, 192L, 255L, 0L);
        }
}

struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern struct Rectangle G_h01_34EC[40];

F_h11_4848()
{
    struct Rectangle *rectangle;

    for (rectangle = G_h01_34EC; rectangle - G_h01_34EC < 40; rectangle++)
        rectangle->passes = 0;
}

extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_8A46();
#define BITTEN 45
#define PART_WIDTH 104
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern int G_h01_8A3E;
extern int G_h01_A45E;
extern long G_h01_A460;
extern int G_h01_94AE;
extern struct ScreenPart G_h01_8A66[13];

/* The jungle is one picture of a tree, 104 pixels wide, side by side. The leaves come on top. When the
 * camera has come to rest, the picture becomes the background things are restored from. */
F_h11_487E(camera_x, x, width, is_background)
int camera_x, x, width, is_background;
{
    int part, last, step, screen_x, done, unused;

    screen_x = x;
    done = 0;
    part = (camera_x + 48) % PART_WIDTH;
    while (done < width) {
        step = (PART_WIDTH - part < width - done) ? (PART_WIDTH - part) : (width - done);
        F_h00_8A46(G_h01_A460, (long)part, 0L, G_h01_46D2, (long)screen_x, 0L,
                  (long)step, 176L, 192L, 255L, 0L);
        done += step;
        screen_x += step;
        part = 0;
    }
    F_h11_55B8();
    part = camera_x / PART_WIDTH;
    last = (camera_x + 320) / PART_WIDTH;
    for (; part <= last; part++) {
        if (G_h01_8A66[part].snake && G_h01_94AE != BITTEN)
            F_h11_645E(G_h01_8A66[part].snake);
    }
    if (is_background) {
        F_h00_8A46(G_h01_46D2, (long)x, 0L, G_h01_46CE, (long)x, 0L,
                  (long)width, 200L, 192L, 255L, 0L);
        G_h01_A45E = G_h01_8A3E;
    }
}

extern int G_h01_8A3E;
extern int G_h01_A45E;

F_h11_49CE()
{
    G_h01_8A3E = 0;
    G_h01_A45E %= 320;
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
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_34E0();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern int G_h01_8A3E;
extern int G_h01_A45E;
extern long G_h01_A460;
extern struct Sprite *G_h01_9F5A;
extern long F_h00_3B16();

F_h11_49EA()
{
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 176L, 192L, 255L, 0L);
    G_h01_9F5A->x = 48;
    G_h01_9F5A->y = 0;
    G_h01_9F5A->frame = 1;
    F_h00_34E0(G_h01_9F5A);
    G_h01_A460 = F_h00_3B16(128, 176);
    F_h00_8A46(G_h01_46D2, 56L, 0L, G_h01_A460, 0L, 0L, 104L, 176L, 192L, 255L, 0L);
    G_h01_A45E = 0;
    G_h01_8A3E = 0;
}

extern int F_h00_3B84();
extern long G_h01_A460;

int F_h11_4A92()
{
    return F_h00_3B84(G_h01_A460);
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
extern int G_h01_94BE;
extern int G_h01_94C0;
extern struct Sprite *G_h01_94DA;
extern struct Step *G_h01_94E8;
extern int G_h01_94DE;
extern int G_h01_94E0;
extern int G_h01_94E4;

F_h11_4AA4()
{
    if (G_h01_94E4 > 0) {
        G_h01_94E4--;
    } else {
        G_h01_94DE++;
        if (G_h01_94DE < G_h01_94E0)
            if (G_h01_94E8 != 0) {
                G_h01_94E8++;
                G_h01_94BE += G_h01_94E8->x;
                G_h01_94C0 += G_h01_94E8->y;
                G_h01_94DA = G_h01_94E8->sprite;
                G_h01_94DA->frame = (char)G_h01_94E8->frame;
                G_h01_94E4 = G_h01_94E8->duration;
            }
    }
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
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define JUMP_OFF 3
#define LEAP 4
#define STAND 5
#define SPLASH 6
#define HANG 8
#define DUCK 10
#define CLIMB_FROM_HIPPO 12
#define CLIMB_TO_RIVER 13
#define KNOCKED 14
#define REACH_LEFT 16
#define REACH_RIGHT 17
#define JUMP 18
#define REACH_UP 19
#define CLIMB_UP 20
#define CLIMB_DOWN 21
#define BITTEN 45
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
extern int G_h01_94E6;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern struct Sprite *G_h01_94DA;
extern struct Step *G_h01_94E8;
extern int G_h01_94DE;
extern int G_h01_94E0;
extern int G_h01_94E4;
extern int G_h01_94B2;
extern int G_h01_94B4;
extern int G_h01_94B6;
extern int G_h01_94D8;
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Step G_h01_94EC[10];
extern struct Step G_h01_958C[10];
extern struct Step G_h01_962C[8];
extern struct Step G_h01_96AC[8];
extern struct Step G_h01_972C[3];
extern struct Step G_h01_975C[3];
extern struct Step G_h01_978C[7];
extern struct Step G_h01_97FC[7];
extern struct Step G_h01_986C[5];
extern struct Step G_h01_98BC[9];
extern struct Step G_h01_994C[9];
extern struct Step G_h01_99DC[2];
extern struct Step G_h01_99FC[2];
extern struct Step G_h01_9ABC[3];
extern struct Step G_h01_9AEC[1];
extern struct Step G_h01_9A1C[5];
extern struct Step G_h01_9A6C[5];
extern struct Step G_h01_9AFC[5];
extern struct Step G_h01_9B4C[7];
extern struct Step G_h01_9BBC[7];

/* Starts the animation of a state and takes its first step. A hanging player leans with the vine. */
F_h11_4B0C(state)
int state;
{
    int top_x;
    int top_y;

    G_h01_94DE = 0;
    G_h01_94E4 = 0;
    G_h01_94E6 = 1;
    G_h01_94E8 = 0;
    switch (state) {
    case CLIMB_UP:
        G_h01_94E0 = 7;
        G_h01_94E8 = G_h01_9B4C;
        break;
    case CLIMB_DOWN:
        G_h01_94E0 = 7;
        G_h01_94E8 = G_h01_9BBC;
        break;
    case SPLASH:
        F_h00_57D2(88);
        G_h01_94C0 = 142;
        G_h01_94E0 = 5;
        G_h01_94E8 = G_h01_9AFC;
        break;
    case REACH_UP:
        G_h01_94E0 = 3;
        G_h01_94E8 = G_h01_9ABC;
        break;
    case JUMP:
        G_h01_94E0 = 5;
        G_h01_94E8 = (G_h01_94B0 == 0) ? G_h01_9A1C : G_h01_9A6C;
        F_h00_57D2(100);
        break;
    case REACH_RIGHT:
        G_h01_94E0 = 2;
        G_h01_94E8 = G_h01_99DC;
        break;
    case REACH_LEFT:
        G_h01_94E0 = 2;
        G_h01_94E8 = G_h01_99FC;
        break;
    case KNOCKED:
        G_h01_94E0 = 1;
        G_h01_94E8 = G_h01_9AEC;
        break;
    case BITTEN:
        G_h01_94E0 = 0;
        break;
    case CLIMB_FROM_HIPPO:
        G_h01_94E0 = 7;
        G_h01_94E8 = G_h01_978C;
        break;
    case CLIMB_TO_RIVER:
        G_h01_94E0 = 7;
        G_h01_94E8 = G_h01_97FC;
        break;
    case JUMP_OFF:
        G_h01_94E0 = 9;
        G_h01_94E8 = (G_h01_94B0 == 1) ? G_h01_98BC : G_h01_994C;
        break;
    case DUCK:
        G_h01_94E0 = 3;
        G_h01_94E8 = (G_h01_94B0 == 1) ? G_h01_972C : G_h01_975C;
        break;
    case LEAP:
        G_h01_94E0 = 8;
        G_h01_94E8 = (G_h01_94B0 == 1) ? G_h01_962C : G_h01_96AC;
        break;
    case STAND:
        G_h01_94E0 = 0;
        G_h01_94E8 = (G_h01_94B0 == 1) ? G_h01_986C : &G_h01_986C[1];
        break;
    case WALK:
        if (G_h01_94B2 != 0) {
            G_h01_94DE = 0;
            G_h01_94E0 = 5;
        } else {
            G_h01_94DE = 5;
            G_h01_94E0 = 10;
        }
        if (G_h01_94B0 == 1)
            G_h01_94E8 = &G_h01_94EC[G_h01_94DE];
        else
            G_h01_94E8 = &G_h01_958C[G_h01_94DE];
        break;
    case FALL:
        G_h01_94B6 = 0;
        G_h01_94B4 = 0;
        G_h01_94E0 = 0;
        G_h01_94DA = G_h01_9F52;
        if (G_h01_94B0 == 1)
            G_h01_94DA->frame = 1;
        else
            G_h01_94DA->frame = 3;
        F_h00_57D2(15);
        break;
    case HANG:
        G_h01_94E0 = 1;
        G_h01_94DA = G_h01_9F4E;
        F_h11_6ED6(G_h01_94D8, &top_x, &top_y, &G_h01_94BE, &G_h01_94C0);
        if (G_h01_94BE < top_x) {
            G_h01_94DA->frame = (G_h01_94B0 == 1) ? 28 : 30;
            if (G_h01_94B0 == 0) {
                G_h01_94BE -= 12;
                G_h01_94C0 += 8;
            } else {
                G_h01_94BE -= 3;
                G_h01_94C0 += 9;
            }
        } else if (G_h01_94BE > top_x) {
            G_h01_94DA->frame = (G_h01_94B0 == 1) ? 29 : 31;
            if (G_h01_94B0 == 0) {
                G_h01_94BE += 0;
                G_h01_94C0 += 10;
            } else {
                G_h01_94BE += 10;
                G_h01_94C0 += 17;
            }
        } else {
            G_h01_94DA->frame = (G_h01_94B0 == 1) ? 23 : 27;
            if (G_h01_94B0 == 0) {
                G_h01_94BE -= 6;
                G_h01_94C0 += 22;
            } else {
                G_h01_94BE += 1;
                G_h01_94C0 += 22;
            }
        }
        G_h01_94BE -= 6;
        G_h01_94C0 -= 21;
        break;
    }
    if (G_h01_94E8 != 0) {
        G_h01_94DA = G_h01_94E8->sprite;
        G_h01_94BE += G_h01_94E8->x;
        G_h01_94C0 += G_h01_94E8->y;
        G_h01_94DA->frame = (char)G_h01_94E8->frame;
        G_h01_94E4 = G_h01_94E8->duration;
    }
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
extern char G_h01_46E0;
#define TWIG_AT_REST 14
#define OF_TWIG 5
#define TWIG_ANIMATION 11
#define COLUMN_WIDTH 53
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
extern struct Twig G_h01_3724[5];
extern int G_h01_371C;
extern int G_h01_371E;
extern int G_h01_3720;
extern int G_h01_3722;
extern struct Sprite *G_h01_9F82;
extern struct Step G_h01_9C8C[3];
extern struct Step G_h01_9CBC[3];
extern struct Step G_h01_9CEC[4];

/* The more difficult the game, the longer a twig stays bent and the more often it snaps. */
F_h11_4EC6()
{
    struct Twig *twig;
    int i;

    for (i = 0; i < 3; i++) {
        G_h01_9C8C[(long)i].sprite = G_h01_9F82;
        G_h01_9CBC[(long)i].sprite = G_h01_9F82;
        G_h01_9C8C[(long)i].duration = 1;
        G_h01_9CBC[(long)i].duration = 1;
    }
    G_h01_9C8C[0].frame = 6;
    G_h01_9C8C[1].frame = 7;
    G_h01_9C8C[2].frame = 6;
    G_h01_9CBC[0].frame = 2;
    G_h01_9CBC[1].frame = 3;
    G_h01_9CBC[2].frame = 2;
    for (i = 0; i < 4; i++)
        G_h01_9CEC[(long)i].sprite = G_h01_9F82;
    G_h01_9CEC[0].frame = 0;
    G_h01_9CEC[1].frame = 1;
    G_h01_9CEC[2].frame = 4;
    G_h01_9CEC[3].frame = 5;
    for (i = 0; i < 5; i++) {
        twig = &G_h01_3724[i];
        twig->x = twig->column * COLUMN_WIDTH;
        twig->y = twig->row * 32 + 32;
        twig->state = TWIG_AT_REST;
        F_h11_54F8(i, OF_TWIG);
        F_h11_41F6(TWIG_ANIMATION, &twig->animation, TWIG_AT_REST, twig->x, twig->y);
    }
    switch (G_h01_46E0) {
    case 0:
        G_h01_371C = 80;
        G_h01_371E = 75;
        G_h01_3720 = 20;
        break;
    case 1:
        G_h01_371C = 70;
        G_h01_371E = 85;
        G_h01_3720 = 20;
        break;
    case 2:
        G_h01_371C = 60;
        G_h01_371E = 90;
        G_h01_3720 = 10;
        break;
    }
    G_h01_3722 = G_h01_3720 * 3;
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
extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
extern struct Twig G_h01_3724[5];
extern long F_h00_75D8();

/* "P": the twigs. */
F_h11_506A(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Twig *twig;

    line = F_h00_75D8(text, 'P');
    F_h00_704E(line, "P %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, " %d ", &number) < 1) {
            F_h00_3674(435);
            goto next_row;
        }
        twig = &G_h01_3724[number];
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d %d\n",
                   &twig->tiles[0], &twig->tiles[1], &twig->tiles[2], &twig->x,
                   &twig->y, &twig->column, &twig->row, &twig->purpose_unknown) != 8)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(444);
    next_row:
        ;
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
extern struct Twig G_h01_3724[5];

F_h11_519C(number)
int number;
{
    struct Twig *twig;

    twig = &G_h01_3724[number];
    F_h11_4610(&twig->animation);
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
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define STAND 5
#define HANG 8
#define DUCK 10
#define CLIMB_FROM_HIPPO 12
#define KNOCKED 14
#define TWIG_AT_REST 14
#define TWIG_BENT 18
#define TWIG_SNAPS 19
#define BY_CAMERA 0
#define OF_TWIG 5
#define TWIG_ANIMATION 11
#define PART_WIDTH 104
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94B6;
extern struct ScreenPart G_h01_8A66[13];
extern struct Twig G_h01_3724[5];
extern int G_h01_371C;
extern int G_h01_371E;
extern int G_h01_3720;
extern int G_h01_3722;
extern int F_h11_45EC();
extern long F_h11_2562();

/* A bent twig knocks down a player who stands before it. Sometimes it snaps back and strikes. */
F_h11_51C0(number)
int number;
{
    struct Twig *twig;
    int must_be_drawn, is_new_state, part;

    twig = &G_h01_3724[number];
    must_be_drawn = 0;
    is_new_state = 0;
    if (G_h01_8A3C)
        G_h01_3722 = G_h01_3720;
    else
        G_h01_3722--;
    switch (twig->state) {
    case TWIG_AT_REST:
        if (G_h01_3722 == 0) {
            twig->state = TWIG_BENT;
            must_be_drawn = 1;
            is_new_state = 1;
        }
        break;
    case TWIG_BENT:
        if (twig->column == G_h01_94BA && twig->row == PLAYER_FEET_ROW &&
            (G_h01_94AE == STAND || G_h01_94AE == WALK || G_h01_94AE == CLIMB_FROM_HIPPO)) {
            G_h01_94AE = KNOCKED;
            F_h11_4B0C(KNOCKED);
        }
        if (G_h01_3722 != 0)
            goto redraw;
        {
            if (((int)F_h00_463E() % 100) < G_h01_371C) {
                twig->state = TWIG_AT_REST;
                G_h01_3722 = G_h01_3720 * 3;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (((int)F_h00_463E() % 100) < G_h01_371E) {
                if (F_h11_25F8(twig->x + 6, twig->y + 12,
                                           G_h01_94BE + (8 >> G_h01_94B0), G_h01_94C0 + 16,
                                           twig->x + 58, twig->y + 64) && G_h01_94AE != HANG) {
                    twig->state = TWIG_SNAPS;
                    must_be_drawn = 1;
                    is_new_state = 1;
                    F_h00_57D2(99);
                }
            }
        }
        break;
    case TWIG_SNAPS:
        if (G_h01_94AE != DUCK) {
            if (F_h11_25F8(twig->x, twig->y,
                                       G_h01_94BE + (8 >> G_h01_94B0), G_h01_94C0 + 16,
                                       twig->x + 64, twig->y + 48)) {
                G_h01_94C0 -= 24;
                if (G_h01_94B6)
                    G_h01_94B6 = 0;
                G_h01_94AE = FALL;
                F_h11_4B0C(FALL);
            }
        }
        if (F_h11_45EC(&twig->animation)) {
            twig->state = TWIG_BENT;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            must_be_drawn = 1;
            F_h11_4474(TWIG_ANIMATION, &twig->animation);
        }
        break;
    }
redraw:
    if (G_h01_8A3C) {
        F_h11_54F8(number, BY_CAMERA);
    } else {
        if (must_be_drawn || F_h11_2562(twig->x + 32, twig->y + 24,
                                                   G_h01_94BE + (8 >> G_h01_94B0), G_h01_94C0 + 16) < 10000) {
            F_h11_54F8(number, OF_TWIG);
        } else {
            part = twig->x / PART_WIDTH;
            if (G_h01_8A66[part].vine || G_h01_8A66[part - 1].vine)
                twig->animation.draws++;
        }
    }
    if (is_new_state)
        F_h11_41F6(TWIG_ANIMATION, &twig->animation, twig->state, twig->x, twig->y);
    if (G_h01_3722 <= 0)
        G_h01_3722 = G_h01_3720;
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
#define OF_TWIG 5
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
extern struct Twig G_h01_3724[5];

F_h11_54F8(number, who)
int number, who;
{
    struct Twig *twig;

    twig = &G_h01_3724[number];
    twig->animation.draws = 2;
    if (twig->animation.redrawn_by == 0 || who == OF_TWIG)
        twig->animation.redrawn_by = who;
    if (who == OF_TWIG) {
        F_h11_4696(twig->x, twig->y, 64, 48, 11);
        if (twig->tiles[0])
            F_h11_5962(twig->tiles[0], OF_TWIG);
        if (twig->tiles[1])
            F_h11_5962(twig->tiles[1], OF_TWIG);
        if (twig->tiles[2])
            F_h11_5962(twig->tiles[2], OF_TWIG);
    }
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
extern int F_h00_34E0();
#define OF_TILE 2
#define COLUMN_WIDTH 53
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_940C[40];
extern int G_h01_37F2;
extern struct Sprite *G_h01_9F5E;
extern struct Sprite *G_h01_9FA2;

/* The leaves of the branches on the screen that something touched, then the diamonds on them. */
F_h11_55B8()
{
    int column, row, first, number, x, y;
    struct Tile *tile;

    if (G_h01_37F2) {
        G_h01_37F2 = 0;
        for (column = 0; column < 24; column++) {
            x = column * COLUMN_WIDTH + (!((column & 1) ^ 1) ? -4 : -24);
            for (row = 2; row >= 0; row--) {
                number = G_h01_8B1C[column][row];
                if (number) {
                    tile = &G_h01_8BEC[(long)number];
                    if (!tile->is_platform) {
                        y = row * 32 + 48;
                        tile->x = x;
                        tile->y = y;
                    }
                }
            }
        }
    }
    first = (G_h01_8A3E - 12) / COLUMN_WIDTH;
    first = (first < 0) ? 0 : first;
    for (column = 6; column >= 0; column--) {
        for (row = 2; row >= 0; row--) {
            number = G_h01_8B1C[first + column][row];
            if (number) {
                tile = &G_h01_8BEC[(long)number];
                if (G_h01_8A3C)
                    F_h11_5962(number, OF_TILE);
                if (tile->draws > 0 && !tile->is_platform) {
                    G_h01_9F5E->x = tile->x - G_h01_8A3E;
                    G_h01_9F5E->y = tile->y;
                    G_h01_9F5E->frame = (char)tile->frame;
                    F_h00_34E0(G_h01_9F5E);
                    tile->draws--;
                    if (!tile->draws)
                        tile->redrawn_by = 0;
                }
            }
        }
    }
    for (column = 6; column >= 0; column--) {
        x = (column + first) * COLUMN_WIDTH - G_h01_8A3E;
        for (row = 2; row >= 0; row--) {
            number = G_h01_8B1C[first + column][row];
            if (number) {
                tile = &G_h01_8BEC[(long)number];
                if (tile->draws > 0) {
                    y = row * 32 + 48;
                    if (G_h01_940C[number] > 0 && !tile->snake) {
                        G_h01_9FA2->x = x + 16;
                        G_h01_9FA2->y = y - 13;
                        F_h00_34E0(G_h01_9FA2);
                    }
                }
            }
        }
    }
}

#define OF_PLAYER 10
#define COLUMN_WIDTH 53
extern int G_h01_8B1C[41][4];

/* The player is given with the size of his picture, so less counts as touched. */
F_h11_583A(x, y, width, height, who)
int x, y, width, height, who;
{
    int number, column, row, last_column, last_row;

    if (who == OF_PLAYER) {
        last_column = x + width;
        last_row = y + height;
        x = (x - 24) / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = (last_column + 24) / COLUMN_WIDTH;
        last_row = (last_row - 16) >> 5;
    } else {
        last_column = x + width;
        last_row = y + height;
        x = x / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = last_column / COLUMN_WIDTH;
        last_row = (last_row - 48) >> 5;
    }
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    for (column = x; column <= last_column; column++)
        for (row = y; row <= last_row; row++) {
            number = G_h01_8B1C[column][row];
            if (number)
                F_h11_5962(number, who);
        }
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
#define OF_TILE 2
#define OF_PLATFORM 3
#define OF_SNAKE 8
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern struct Tile G_h01_8BEC[40];

F_h11_5962(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    tile->draws = 2;
    if (tile->redrawn_by == 0 || who == OF_TILE)
        tile->redrawn_by = who;
    if (who != OF_PLATFORM && tile->is_platform)
        F_h11_5C42(number, OF_TILE);
    if (who != OF_SNAKE && tile->snake)
        F_h11_66FE(tile->snake, OF_TILE);
}

#define OF_TILE 2
extern int G_h01_37EC;

F_h11_59E6()
{
    int i;

    for (i = 1; i < G_h01_37EC; i++)
        F_h11_5962(i, OF_TILE);
}

#define COLUMN_WIDTH 53
extern int G_h01_37F4[40];

/* Fills the table when asked to; otherwise the x where a branch in this column ends. */
F_h11_5A12(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            G_h01_37F4[i] = (i + 1) * COLUMN_WIDTH + 2;
    } else
        return G_h01_37F4[column];
}

#define COLUMN_WIDTH 53
extern int G_h01_3844[40];

F_h11_5A62(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            G_h01_3844[i] = i * COLUMN_WIDTH - 2;
    } else
        return G_h01_3844[column];
}

extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_8B1C[41][4];

/* Looks for a branch to jump to: to the left (0), to the right (1) or above (2); beside the player one row
 * higher (2) or lower (3). */
F_h11_5AB0(direction, which_row, result)
int direction;
int which_row;
int *result;
{
    int found;
    int column;
    int row;

    found = 0;
    column = G_h01_94BA;
    if (direction == 1)
        column++;
    else if (direction == 0)
        column--;
    if (column < 0)
        goto invalid_row;
    if (column <= 40)
        goto select;
invalid_row:
    goto done;

select:
    if (direction == 0 || direction == 1) {
        if (which_row == 2) {
            if ((row = G_h01_94BC - 1) >= 0)
                if (G_h01_8B1C[column][row]) {
                    *result = row;
                    found = 1;
                }
        } else if (which_row == 3) {
            if ((row = G_h01_94BC + 1) < 3)
                if (G_h01_8B1C[column][row]) {
                    *result = row;
                    found = 1;
                }
        }
    } else if (direction == 2) {
        if (G_h01_94BC > 0) {
            if (G_h01_8B1C[column][G_h01_94BC - 1]) {
                *result = G_h01_94BC - 1;
                found = 1;
            }
        }
    }
done:
    return found;
}

extern int G_h01_8B1C[41][4];

F_h11_5BC4(column, row)
int *column, *row;
{
    int i, j;

    for (i = 0; i < 6; i++)
        for (j = 0; j < 3; j++)
            if (G_h01_8B1C[i][j]) {
                *column = i;
                *row = j;
                return;
            }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern struct Tile G_h01_8BEC[40];

F_h11_5C1A(number)
int number;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    F_h11_4610(&tile->animation);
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
#define OF_TILE 2
#define OF_PLATFORM 3
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern struct Tile G_h01_8BEC[40];

F_h11_5C42(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    tile->animation.draws = 2;
    if (tile->animation.redrawn_by == 0 || who == OF_PLATFORM)
        tile->animation.redrawn_by = who;
    if (who == OF_PLATFORM) {
        F_h11_4696(tile->x, tile->y - 6, 72, 32, 24);
        if (tile->neighbour)
            F_h11_5962(tile->neighbour, OF_TILE);
        if (tile->other_neighbour)
            F_h11_5962(tile->other_neighbour, OF_TILE);
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern struct Tile G_h01_8BEC[40];

F_h11_5CEA(number)
int number;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    return tile->animation.draws > 0 ? 1 : 0;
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
#define JUMP 18
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define BY_CAMERA 0
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern int G_h01_94B6;
extern struct Tile G_h01_8BEC[40];
extern int G_h01_7A92;

/* A platform starts to tilt when the player steps on it and rests again when he left. */
F_h11_5D14(number)
int number;
{
    struct Tile *platform;
    int x, y, must_be_drawn, state;

    platform = &G_h01_8BEC[number];
    must_be_drawn = 0;
    state = platform->state;
    switch (platform->state) {
    case PLATFORM_AT_REST:
        if (PLAYER_FEET_ROW == platform->row && platform->column == G_h01_94BA) {
            G_h01_94B4 = 1;
            G_h01_94D6 = number;
            state = PLATFORM_TILTS;
            must_be_drawn = 1;
        }
        break;
    case PLATFORM_TILTS:
        if ((platform->column != G_h01_94BA && G_h01_94AE != JUMP) || G_h01_94B6) {
            state = PLATFORM_AT_REST;
            G_h01_94B4 = 0;
            G_h01_94D6 = 0;
            G_h01_37F0 = 0;
            G_h01_37EE = 0;
            must_be_drawn = 1;
        } else {
            must_be_drawn = 1;
            F_h11_4474(PLATFORM_ANIMATION, &platform->animation);
        }
        break;
    default:
        break;
    }
    if (platform->state != state) {
        platform->state = state;
        F_h11_41F6(PLATFORM_ANIMATION, &platform->animation, state, platform->x, platform->y);
    }
    if (G_h01_8A3C) {
        F_h11_5C42(number, BY_CAMERA);
    } else if (must_be_drawn) {
        F_h11_5C42(number, OF_PLATFORM);
    } else if (G_h01_7A92 && F_h11_37A0(G_h01_7A92, &x, &y) &&
               F_h11_25F8(platform->x, platform->y - 6, x, y, platform->x + 64, platform->y + 32)) {
        F_h11_5C42(number, OF_PLATFORM);
    }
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
#define PLATFORM_AT_REST 1
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_94B4;
extern int G_h01_94D6;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];

F_h11_5EC0(number)
int number;
{
    struct Tile *platform;

    platform = &G_h01_8BEC[number];
    platform->state = PLATFORM_AT_REST;
    G_h01_94B4 = 0;
    G_h01_94D6 = 0;
    G_h01_37F0 = 0;
    G_h01_37EE = 0;
    F_h11_5C42(number, OF_PLATFORM);
    F_h11_41F6(PLATFORM_ANIMATION, &platform->animation, PLATFORM_AT_REST, platform->x, platform->y);
}


F_h11_5F2A(left, right, top, bottom, x1, x2, y1, y2)
int left, right, top, bottom, x1, x2, y1, y2;
{
    return (F_h11_25D6(left, x1, right) || F_h11_25D6(left, x2, right)) &&
        (F_h11_25D6(top, y1, bottom) || F_h11_25D6(top, y2, bottom)) ? 1 : 0;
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern struct Tile G_h01_8BEC[40];

F_h11_5F90(number)
int number;
{
    struct Tile *tile;

    tile = &G_h01_8BEC[number];
    return tile->row;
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
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];

/* The player stands on the slope: his height follows the tilt and his place on the platform. At the
 * steepest step he slides 5 pixels down when he stands near the low end. */
F_h11_5FB2(number)
int number;
{
    struct Tile *platform;
    int shift_y;
    int shift_x;

    platform = &G_h01_8BEC[number];
    shift_y = (int)(((float)G_h01_94BE - (float)platform->x) * (float)platform->animation.shown->tilt / 104.0);
    shift_x = 0;
    if (platform->animation.shown->frame == 2) {
        if (PLAYER_MIDDLE_X - G_h01_37F0 - platform->x > 45) {
            shift_y += 5;
            shift_x = -5;
        }
    }
    G_h01_94C0 += shift_y - G_h01_37EE;
    G_h01_94BE += shift_x - G_h01_37F0;
    G_h01_37EE = shift_y;
    G_h01_37F0 = shift_x;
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
extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_8B1C[41][4];
extern struct Tile G_h01_8BEC[40];
extern int G_h01_37EC;
extern long F_h00_75D8();

/* "A": the map, four rows by column. "B": the branches it names. */
F_h11_6080(text)
char *text;
{
    char *line;
    int rows;
    struct Tile *tile;
    int i;

    line = F_h00_75D8(text, 'A');
    if (F_h00_704E(line, "A %d", &rows) < 1)
        F_h00_3674(231);
    NEXT_LINE(line);
    for (i = 0; i < rows; ++i) {
        if (F_h00_704E(line, "%*d %d %d %d %d\n",
                   &G_h01_8B1C[i][0], &G_h01_8B1C[i][1], &G_h01_8B1C[i][2], &G_h01_8B1C[i][3]) == 4)
            NEXT_LINE(line);
        else
            F_h00_3674(241);
    }
    line = F_h00_75D8(text, 'B');
    if (F_h00_704E(line, "B %d", &rows) < 1)
        F_h00_3674(88);
    G_h01_37EC = rows;
    if (G_h01_37EC > 40)
        F_h00_3674(89);
    NEXT_LINE(line);
    for (i = 0, tile = G_h01_8BEC; i < rows; ++i, ++tile) {
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d %d %d %d %d\n",
                   &tile->column, &tile->row, &tile->x, &tile->y,
                   &tile->purpose_unknown, &tile->frame, &tile->is_platform, &tile->snake,
                   &tile->purpose_unknown_too, &tile->neighbour, &tile->other_neighbour) == 11)
            NEXT_LINE(line);
        else
            F_h00_3674(89);
    }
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
extern char G_h01_46E0;
extern unsigned int F_h00_463E();
#define PLATFORM_AT_REST 1
#define OF_TILE 2
#define OF_PLATFORM 3
#define PLATFORM_ANIMATION 24
#define COLUMN_WIDTH 53
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];
extern int G_h01_940C[40];
extern int G_h01_37EC;
extern int G_h01_37F2;

/* One branch in four gets a diamond. The difficulty chooses a number here that nothing uses. */
F_h11_62B4(is_first)
int is_first;
{
    int i, unused, unused_too;

    G_h01_37F2 = 1;
    switch (G_h01_46E0) {
    case 0:
        unused = 35;
        break;
    case 1:
        unused = 25;
        break;
    case 2:
        unused = 15;
        break;
    }
    for (i = 1; i < G_h01_37EC; i++) {
        F_h11_5962(i, OF_TILE);
        if (G_h01_8BEC[i].is_platform != 0) {
            G_h01_8BEC[i].state = PLATFORM_AT_REST;
            G_h01_8BEC[i].x = G_h01_8BEC[i].column * COLUMN_WIDTH + ((((G_h01_8BEC[i].column & 1) ^ 1) == 0) ? 4 : -8) - 1;
            G_h01_8BEC[i].y = G_h01_8BEC[i].row * 32 + 48;
            F_h11_5C42(i, OF_PLATFORM);
            F_h11_41F6(PLATFORM_ANIMATION, &G_h01_8BEC[i].animation, PLATFORM_AT_REST, G_h01_8BEC[i].x, G_h01_8BEC[i].y);
        } else if (is_first && F_h00_463E() % 100 < 25)
            G_h01_940C[i] = 1;
    }
    G_h01_37F0 = 0;
    G_h01_37EE = 0;
    if (is_first) {
        unused_too = F_h11_5A62(1, 0);
        unused_too = F_h11_5A12(1, 0);
    }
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern struct Snake G_h01_A464[6];

F_h11_645E(number)
int number;
{
    struct Snake *snake;

    snake = &G_h01_A464[number];
    F_h11_4610(&snake->animation);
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
#define FALL 2
#define SNAKE_WAITS 20
#define SNAKE_BITES 45
#define OF_SNAKE 8
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern struct Snake G_h01_A464[6];
extern int F_h11_45EC();

/* After the bite the player falls. */
F_h11_6486(number)
int number;
{
    struct Snake *snake;

    snake = &G_h01_A464[number];
    snake->countdown--;
    switch (snake->state) {
    case SNAKE_WAITS:
        break;
    case SNAKE_BITES:
        G_h01_8A3C = 3;
        if (F_h11_45EC(&snake->animation)) {
            snake->state = SNAKE_WAITS;
            F_h11_66FE(number, OF_SNAKE);
            F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
            G_h01_94AE = FALL;
            F_h11_4B0C(FALL);
        } else {
            F_h11_66FE(number, OF_SNAKE);
            F_h11_4474(OF_SNAKE, &snake->animation);
        }
        break;
    }
    if (G_h01_8A3C != 0)
        F_h11_66FE(number, OF_SNAKE);
    if (snake->countdown <= 0)
        snake->countdown = 20;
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
extern int F_h00_57D2();
#define WALK 1
#define FALL 2
#define STAND 5
#define SPLASH 6
#define LOST 7
#define CLIMB_FROM_HIPPO 12
#define KNOCKED 14
#define JUMP 18
#define REACH_UP 19
#define BITTEN 45
#define SNAKE_BITES 45
#define OF_SNAKE 8
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
#define PLAYER_FEET_ROW ((G_h01_94C0 + 14) >> 5)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern int G_h01_8A3C;
extern int G_h01_94AE;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_94BA;
extern int G_h01_94B6;
extern int G_h01_94D4;
extern struct Snake G_h01_A464[6];

/* A snake bites whoever comes close and throws off whoever stands on its branch. */
F_h11_6582(number)
int number;
{
    struct Snake *snake;
    int is_bitten;
    int x;
    int y;

    snake = G_h01_A464 + number;
    is_bitten = 0;
    x = PLAYER_MIDDLE_X;
    y = G_h01_94C0 + 16;
    if (G_h01_94AE == REACH_UP)
        y += 8;
    else if (G_h01_94AE == JUMP)
        x -= 16;
    if (snake->state != SNAKE_BITES && G_h01_94AE != FALL && G_h01_94AE != SPLASH && G_h01_94AE != LOST) {
        if (F_h11_25F8(snake->x + 16, snake->y, x, y, snake->x + 48, snake->y + 56) != 0) {
            if (G_h01_94B6 != 0) {
                G_h01_94B6 = 0;
                G_h01_94D4 = 0;
            }
            G_h01_94AE = BITTEN;
            F_h11_4B0C(G_h01_94AE);
            snake->state = SNAKE_BITES;
            F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_BITES, snake->x, snake->y);
            F_h00_57D2(98);
            G_h01_8A3C = 3;
            is_bitten = 1;
        } else if (snake->column == G_h01_94BA && PLAYER_FEET_ROW == snake->row &&
                   (G_h01_94AE == CLIMB_FROM_HIPPO || G_h01_94AE == WALK || G_h01_94AE == STAND)) {
            G_h01_94AE = KNOCKED;
            F_h11_4B0C(KNOCKED);
        }
    }
    return is_bitten;
}

struct Record { int padding[11],state,value; char tail[14]; };
extern struct Record G_h01_A464[36];
F_h11_66FE(a,b) int a,b; { struct Record *p; p=&G_h01_A464[a]; p->state=2; if(!p->value || b==8)p->value=b; }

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
extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern struct Snake G_h01_A464[6];
extern long F_h00_75D8();

/* "S": the snakes. */
F_h11_67B0(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Snake *snake;

    line = F_h00_75D8(text, 'S');
    F_h00_704E(line, "S %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, " %d ", &number) < 1) {
            F_h00_3674(521);
            goto next_row;
        }
        snake = &G_h01_A464[number];
        if (F_h00_704E(line, "%*d %d %d %d %d\n",
                   &snake->column, &snake->row, &snake->x, &snake->y) != 4)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(523);
    next_row:
        ;
    }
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
#define SNAKE_WAITS 20
#define OF_SNAKE 8
#define COLUMN_WIDTH 53
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
extern struct Snake G_h01_A464[6];
extern struct Sprite *G_h01_9F7E;
extern struct Step G_h01_9EAC[6];

F_h11_68B0()
{
    struct Snake *snake;
    int i;

    i = 0;
    do {
        G_h01_9EAC[i].sprite = G_h01_9F7E;
        ++i;
    } while (i < 6);
    G_h01_9EAC[0].frame = 0;
    G_h01_9EAC[1].frame = 1;
    G_h01_9EAC[1].duration = 1;
    G_h01_9EAC[2].frame = 2;
    G_h01_9EAC[2].duration = 1;
    G_h01_9EAC[3].frame = 3;
    G_h01_9EAC[3].duration = 4;
    G_h01_9EAC[4].frame = 2;
    G_h01_9EAC[4].duration = 1;
    G_h01_9EAC[5].frame = 1;
    G_h01_9EAC[5].duration = 1;
    i = 1;
    do {
        snake = &G_h01_A464[i];
        snake->x = snake->column * COLUMN_WIDTH;
        snake->y = snake->row * 32 + 33;
        snake->state = SNAKE_WAITS;
        snake->countdown = 20;
        F_h11_41F6(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
        ++i;
    } while (i < 6);
}

struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];

/* A vine hangs straight down at first: 192 of 256 parts of a turn. */
F_h11_69A4()
{
    struct Vine *vine;
    int i;

    i = 0;
    do {
        vine = &G_h01_A554[i];
        vine->x = vine->top_x;
        vine->y = vine->top_y + vine->length;
        vine->drawn_x = vine->previous_x = vine->x;
        vine->drawn_y = vine->previous_y = vine->y;
        vine->angle = 192;
        vine->pen = 8;
        vine->unused = 1;
        ++i;
    } while (i < 10);
}

extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];
extern int G_h01_945C[40];
extern long F_h00_75D8();

/* "V": the vines. "J": which vine a player can grab from each column. */
F_h11_6A44(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Vine *vine;

    line = F_h00_75D8(text, 'V');
    F_h00_704E(line, "V %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d", &number) < 1) {
            F_h00_3674(888);
            goto next_vine;
        }
        vine = &G_h01_A554[number];
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d %d\n",
                   &vine->top_x, &vine->top_y, &vine->length, &vine->first_angle,
                   &vine->last_angle, &vine->turn, &vine->tile, &vine->other_tile) != 8)
            goto bad_vine;
        NEXT_LINE(line);
        goto next_vine;
    bad_vine:
        F_h00_3674(890);
    next_vine:
        ;
    }
    line = F_h00_75D8(text, 'J');
    F_h00_704E(line, "J %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d", &number) < 1) {
            F_h00_3674(988);
            goto next_column;
        }
        if (F_h00_704E(line, "%*d %d \n", &G_h01_945C[number]) != 1)
            goto bad_column;
        NEXT_LINE(line);
        goto next_column;
    bad_column:
        F_h00_3674(990);
    next_column:
        ;
    }
}

#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern int G_h01_8A3E;
extern struct Vine G_h01_A554[10];

F_h11_6C3A(number)
int number;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    *G_h01_5370 = (char)vine->pen;
    DRAW_LINE(vine->top_x - G_h01_8A3E, vine->top_y, vine->x - G_h01_8A3E, vine->y);
    vine->previous_x = vine->drawn_x;
    vine->drawn_x = vine->x;
    vine->previous_y = vine->drawn_y;
    vine->drawn_y = vine->y;
}

extern int F_h00_57D2();
#define HANG 8
#define OF_VINE 4
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern int G_h01_94AE;
extern int G_h01_94D8;
extern struct Vine G_h01_A554[10];

/* The vine swings between its two angles; a player on it hears it turn. */
F_h11_6CFE(number)
int number;
{
    struct Vine *vine;
    int width;
    int height;

    vine = &G_h01_A554[number];
    vine->angle += vine->turn;
    if (vine->angle > vine->last_angle) {
        vine->turn *= -1;
        if (G_h01_94AE == HANG && number == G_h01_94D8)
            F_h00_57D2(90);
    } else {
        if (vine->angle < vine->first_angle) {
            vine->turn *= -1;
            if (G_h01_94AE == HANG && number == G_h01_94D8)
                F_h00_57D2(93);
        }
    }
    vine->x = vine->top_x + (F_h11_729C(vine->angle - 128) * vine->length) / 256;
    vine->y = vine->top_y + (F_h11_727A(vine->angle - 128) * vine->length) / 256;
    if (vine->top_x <= vine->previous_x) {
        width = vine->previous_x - vine->top_x;
        vine->previous_x = vine->top_x;
    } else {
        width = vine->top_x - vine->previous_x;
    }
    width += 16;
    height = vine->previous_y - vine->top_y + 1;
    F_h11_4696(vine->previous_x, vine->top_y, width, height, number + 28);
    if (vine->tile)
        F_h11_5962(vine->tile, OF_VINE);
    if (vine->other_tile)
        F_h11_5962(vine->other_tile, OF_VINE);
}

struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];

F_h11_6ED6(number, top_x, top_y, x, y)
int number, *top_x, *top_y, *x, *y;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    *top_x = vine->top_x;
    *top_y = vine->top_y;
    *x = vine->x;
    *y = vine->y;
}

#define COLUMN_WIDTH 53
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];

F_h11_6F20(column, row, number)
int column, row, number;
{
    struct Vine *vine;
    int vine_column, vine_row;

    vine = &G_h01_A554[number];
    vine_column = vine->x / COLUMN_WIDTH;
    vine_row = (vine->y - 48) >> 5;
    return vine_column == column && vine_row == row ? 1 : 0;
}

extern char G_h01_46E0;
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];
extern long F_h11_2562();

/* The squared reach is three times as large in the easy game and twice in the middle one. */
int F_h11_6F78(number, x, y, reach)
int number;
int x;
int y;
int reach;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    switch (G_h01_46E0) {
    case 0:
        reach *= 3;
        break;
    case 1:
        reach *= 2;
        break;
    case 2:
        break;
    }
    return number > 0 && (long)reach > F_h11_2562(x, y, vine->x, vine->y);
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
#define OF_TREASURE 9
#define COLUMN_WIDTH 53
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern struct Goal G_h01_A6A8[3];
extern struct Sprite *G_h01_9F76;

F_h11_6FFE()
{
    struct Goal *treasure;
    int i;

    for (i = 1, treasure = G_h01_A6A8; i < 3; i++, treasure++) {
        treasure->x = treasure->column * COLUMN_WIDTH + 12;
        treasure->y = (treasure->row << 5) + 21;
        F_h11_717A(i, OF_TREASURE);
    }
    G_h01_9F76->frame = 0;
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
extern int F_h00_34E0();
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern struct Goal G_h01_A6A8[3];
extern struct Sprite *G_h01_9F76;

F_h11_706C(number)
int number;
{
    struct Goal *treasure;

    treasure = &G_h01_A6A8[number];
    if (G_h01_8A3C > 0 || treasure->draws > 0) {
        G_h01_9F76->x = treasure->x - G_h01_8A3E;
        G_h01_9F76->y = treasure->y;
        F_h00_34E0(G_h01_9F76);
        treasure->draws = G_h01_8A3C ? 2 : treasure->draws - 1;
    }
}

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

struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern struct Goal G_h01_A6A8[3];

F_h11_717A(number)
int number;
{
    G_h01_A6A8[number].draws = 2;
}

extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern struct Goal G_h01_A6A8[3];
extern long F_h00_75D8();

/* "X": the treasure. */
F_h11_7194(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Goal *treasure;

    line = F_h00_75D8(text, 'X');
    F_h00_704E(line, "X %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d ", &number) < 1) {
            F_h00_3674(914);
            goto next_row;
        }
        treasure = &G_h01_A6A8[number];
        if (F_h00_704E(line, "%*d %d %d\n",
                   &treasure->column, &treasure->row) != 2)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(917);
    next_row:
        ;
    }
}

extern int G_h01_1322[64];

/* 256 parts are a full turn. */
unsigned F_h11_727A(angle)
unsigned angle;
{
    return G_h01_1322[(angle >> 2) & 63];
}

extern int G_h01_13A2[64];

unsigned F_h11_729C(angle)
unsigned angle;
{
    return G_h01_13A2[(angle >> 2) & 63];
}

