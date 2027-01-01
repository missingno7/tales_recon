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
