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
