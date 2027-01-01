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

F_h11_6ED6(number, top_x, top_y, x, y)
int number, *top_x, *top_y, *x, *y;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    *top_x = vine->top_x;
    *top_y = vine->top_y;
    *x = vine->x;
    *y = vine->y;
}
