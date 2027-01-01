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
