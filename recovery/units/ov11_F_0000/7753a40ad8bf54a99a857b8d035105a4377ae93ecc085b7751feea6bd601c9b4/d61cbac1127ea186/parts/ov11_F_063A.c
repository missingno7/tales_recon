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
