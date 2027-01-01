struct TextBlock {
    unsigned int length;
    char *text;
};
extern long F_h00_0976();
extern int F_h00_35DC();
extern struct TextBlock *G_h01_6EA8;

/* Part 1 is the description of the company, 2 its good and 3 its bad news. */
F_h07_18F8(unused, part, x, y)
int unused;
int part;
int x;
int y;
{
    int i;
    int lines;
    long unused_too;
    char line[60];
    long text;

    for (i = 0; i < 60; i++)
        line[i] = 0;
    text = G_h01_6EA8->text;
    text = F_h00_0976(text, line);
    text = F_h00_0976(text, line);
    if (part == 1)
        lines = 6;
    else if (part == 2) {
        for (i = 0; i < 6; i++)
            text = F_h00_0976(text, line);
        lines = 2;
    } else if (part == 3) {
        for (i = 0; i < 8; i++)
            text = F_h00_0976(text, line);
        lines = 2;
    }
    for (i = 0; i < lines; i++) {
        text = F_h00_0976(text, line);
        F_h00_35DC(x, y, line, 1, 0);
        y += 10;
    }
}
