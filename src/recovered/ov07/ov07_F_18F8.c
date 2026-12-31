struct Input {
    char pad[2];
    long text;
};

extern struct Input *G_h01_6EA8;
extern long copy_text_line();
extern int draw_text();

recovered(unused, mode, x, y)
int unused;
int mode;
int x;
int y;
{
    int i;
    int limit;
    long unused_local;
    char data[60];
    long text;

    for (i = 0; i < 60; i++)
        data[i] = 0;
    text = G_h01_6EA8->text;
    text = copy_text_line(text, data);
    text = copy_text_line(text, data);
    if (mode == 1)
        limit = 6;
    else if (mode == 2) {
        for (i = 0; i < 6; i++)
            text = copy_text_line(text, data);
        limit = 2;
    } else if (mode == 3) {
        for (i = 0; i < 8; i++)
            text = copy_text_line(text, data);
        limit = 2;
    }
    for (i = 0; i < limit; i++) {
        text = copy_text_line(text, data);
        draw_text(x, y, data, 1, 0);
        y += 10;
    }
}
