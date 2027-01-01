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
#define MONKEY_WAITS 13
#define MONKEY_IS_ABOVE 16
#define OF_MONKEY 2
#define OF_COCONUT 11
#define PART_WIDTH 104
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
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
extern int G_h01_8A3E;
extern struct ScreenPart G_h01_8A66[13];
extern struct Monkey G_h01_9FCE[6];
extern int G_h01_7A92;
extern int G_h01_A14E;

/* A coconut flies left until it leaves the screen, or falls until it reaches the river. */
F_h11_3532(number)
int number;
{
    struct Monkey *monkey;
    int part;

    monkey = &G_h01_9FCE[number];
    if (monkey->coconut_flies != 1)
        goto done;
    if (monkey->animation.step == 0)
        goto fall;
    if (monkey->coconut_falls != 0)
        goto fall;
    if (monkey->coconut_x > G_h01_8A3E - 16)
        goto is_on_screen;
    monkey->state = MONKEY_WAITS;
    monkey->coconut_flies = 0;
    G_h01_7A92 = 0;
    F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_WAITS, monkey->x, monkey->y);
    goto moved;
is_on_screen:
    if (monkey->coconut_x < G_h01_8A3E + 320)
        goto fly;
    monkey->coconut_flies = 0;
    goto moved;
fly:
    if (G_h01_A14E)
        goto fly_on;
    G_h01_A14E = 1;
    monkey->coconut_x -= 32;
    goto moved;
fly_on:
    monkey->coconut_x -= 8;
moved:
    goto redraw;
fall:
    if (monkey->coconut_falls != 3)
        goto redraw;
    if (monkey->animation.step <= 2)
        goto redraw;
    monkey->coconut_y += 8;
    if (monkey->coconut_y < 169)
        goto redraw;
    monkey->state = MONKEY_IS_ABOVE;
    monkey->coconut_flies = 0;
    F_h11_41F6(OF_MONKEY, &monkey->animation, MONKEY_IS_ABOVE, monkey->x, monkey->y);
redraw:
    F_h11_4696(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    F_h11_583A(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, OF_COCONUT);
    part = monkey->coconut_previous_x / PART_WIDTH;
    if (G_h01_8A66[part].twig)
        F_h11_54F8(G_h01_8A66[part].twig, OF_COCONUT);
done:
    ;
}
