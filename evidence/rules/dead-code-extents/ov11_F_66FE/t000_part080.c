extern int F_h00_57D2();
#define HANG 8
#define OF_VINE 4
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern int G_h01_94AE;
extern int G_h01_94D8;
extern struct Vine G_h01_A554[10];

/* The vine swings between its two angles; a player on it hears it turn. */
F_h11_6CFE(number)
int number;
{
    struct Vine *vine;
    int width;
    int height;

    vine = &G_h01_A554[number];
    vine->angle += vine->turn;
    if (vine->angle > vine->last_angle) {
        vine->turn *= -1;
        if (G_h01_94AE == HANG && number == G_h01_94D8)
            F_h00_57D2(90);
    } else {
        if (vine->angle < vine->first_angle) {
            vine->turn *= -1;
            if (G_h01_94AE == HANG && number == G_h01_94D8)
                F_h00_57D2(93);
        }
    }
    vine->x = vine->top_x + (F_h11_729C(vine->angle - 128) * vine->length) / 256;
    vine->y = vine->top_y + (F_h11_727A(vine->angle - 128) * vine->length) / 256;
    if (vine->top_x <= vine->previous_x) {
        width = vine->previous_x - vine->top_x;
        vine->previous_x = vine->top_x;
    } else {
        width = vine->top_x - vine->previous_x;
    }
    width += 16;
    height = vine->previous_y - vine->top_y + 1;
    F_h11_4696(vine->previous_x, vine->top_y, width, height, number + 28);
    if (vine->tile)
        F_h11_5962(vine->tile, OF_VINE);
    if (vine->other_tile)
        F_h11_5962(vine->other_tile, OF_VINE);
}
