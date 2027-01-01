#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern int G_h01_8A3E;
extern struct Vine G_h01_A554[10];

F_h11_6C3A(number)
int number;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    *G_h01_5370 = (char)vine->pen;
    DRAW_LINE(vine->top_x - G_h01_8A3E, vine->top_y, vine->x - G_h01_8A3E, vine->y);
    vine->previous_x = vine->drawn_x;
    vine->drawn_x = vine->x;
    vine->previous_y = vine->drawn_y;
    vine->drawn_y = vine->y;
}
