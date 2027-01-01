extern char G_h01_46E0;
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
extern long F_h11_2562();

/* The squared reach is three times as large in the easy game and twice in the middle one. */
int F_h11_6F78(number, x, y, reach)
int number;
int x;
int y;
int reach;
{
    struct Vine *vine;

    vine = &G_h01_A554[number];
    switch (G_h01_46E0) {
    case 0:
        reach *= 3;
        break;
    case 1:
        reach *= 2;
        break;
    case 2:
        break;
    }
    return number > 0 && (long)reach > F_h11_2562(x, y, vine->x, vine->y);
}
