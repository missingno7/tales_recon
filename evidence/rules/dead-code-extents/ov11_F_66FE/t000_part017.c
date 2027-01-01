#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();

F_h11_2664(x, y, width, height, pen)
int x, y, width, height;
char pen;
{
    *G_h01_5370 = pen;
    DRAW_LINE(x, y, x + width, y);
    DRAW_LINE(x, y + height, x + width, y + height);
    DRAW_LINE(x, y, x, y + height);
    DRAW_LINE(x + width, y, x + width, y + height);
}
