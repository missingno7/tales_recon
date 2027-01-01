struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define PLAYER_MIDDLE_X ((8 >> G_h01_94B0) + G_h01_94BE)
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern int G_h01_37F0;
extern int G_h01_37EE;
extern struct Tile G_h01_8BEC[40];

/* The player stands on the slope: his height follows the tilt and his place on the platform. At the
 * steepest step he slides 5 pixels down when he stands near the low end. */
F_h11_5FB2(number)
int number;
{
    struct Tile *platform;
    int shift_y;
    int shift_x;

    platform = &G_h01_8BEC[number];
    shift_y = (int)(((float)G_h01_94BE - (float)platform->x) * (float)platform->animation.shown->tilt / 104.0);
    shift_x = 0;
    if (platform->animation.shown->frame == 2) {
        if (PLAYER_MIDDLE_X - G_h01_37F0 - platform->x > 45) {
            shift_y += 5;
            shift_x = -5;
        }
    }
    G_h01_94C0 += shift_y - G_h01_37EE;
    G_h01_94BE += shift_x - G_h01_37F0;
    G_h01_37EE = shift_y;
    G_h01_37F0 = shift_x;
}
