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
