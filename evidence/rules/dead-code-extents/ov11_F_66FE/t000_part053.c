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
