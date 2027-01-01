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
