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

#define OF_BIRD 12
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
