#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define EXIT_BOX 192
#define BUY_BOX 224
#define SELL_BOX 256
#define UNUSED_BOX 288
#define DRAW_BOX(left, top, right, bottom) \
    DRAW_LINE(left, top, right, top); \
    DRAW_LINE(left, bottom, right, bottom); \
    DRAW_LINE(left, top, left, bottom); \
    DRAW_LINE(right, top, right, bottom)

F_h07_0F30(box)
int box;
{
    *G_h01_5370 = 12;
    switch (box) {
    case EXIT_BOX:
        DRAW_BOX(box, 174, box + 25, 194);
        break;
    case BUY_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case SELL_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case UNUSED_BOX:
        DRAW_BOX(box, 172, box + 24, 197);
        break;
    default:
        break;
    }
}
