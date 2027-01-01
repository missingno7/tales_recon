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
