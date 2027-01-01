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
