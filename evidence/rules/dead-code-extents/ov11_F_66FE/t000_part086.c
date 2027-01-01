extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
extern struct Goal G_h01_A6A8[3];
extern long F_h00_75D8();

/* "X": the treasure. */
F_h11_7194(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Goal *treasure;

    line = F_h00_75D8(text, 'X');
    F_h00_704E(line, "X %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (F_h00_704E(line, "%d ", &number) < 1) {
            F_h00_3674(914);
            goto next_row;
        }
        treasure = &G_h01_A6A8[number];
        if (F_h00_704E(line, "%*d %d %d\n",
                   &treasure->column, &treasure->row) != 2)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(917);
    next_row:
        ;
    }
}
