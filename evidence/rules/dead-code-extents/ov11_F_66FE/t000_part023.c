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
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define MONKEY_CLIMBS_UP 11
#define MONKEY_CLIMBS_DOWN 12
#define MONKEY_WAITS 13
#define MONKEY_IS_AWAY 14
#define MONKEY_THROWS 15
#define MONKEY_IS_ABOVE 16
#define MONKEY_THROWS_DOWN 17
#define MONKEY_LAUGHS 18
#define OF_MONKEY 2
#define OF_MONKEY_BACKGROUND 7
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
extern int G_h01_8A3C;
extern int G_h01_94B0;
extern int G_h01_94BE;
extern int G_h01_94C0;
extern struct Monkey G_h01_9FCE[6];
extern int G_h01_34E8;
extern int G_h01_34EA;
extern int G_h01_131A[3];
extern int G_h01_7A92;
extern int G_h01_A14E;
extern int G_h01_1320;
extern int F_h11_45EC();

/* One decision of a monkey each few passes: to climb towards the player's height, to throw a coconut
 * along the branches or to let one fall on him. */
F_h11_2EEA(number)
int number;
{
    struct Monkey *monkey;
    int must_be_drawn;
    int is_new_state;
    int is_at_end;

    monkey = &G_h01_9FCE[number];
    must_be_drawn = 0;
    is_new_state = 0;
    is_at_end = F_h11_45EC(&monkey->animation);
    monkey->countdown--;
    must_be_drawn = 1;
    switch (monkey->state) {
    case MONKEY_IS_AWAY:
        if (monkey->countdown == 0) {
            if (monkey->x > G_h01_94BE && monkey->climbs != 0 &&
                (int)F_h00_463E() % 100 < 75) {
                monkey->state = MONKEY_CLIMBS_DOWN;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->x > (PLAYER_MIDDLE_X - 32) &&
                       (int)F_h00_463E() % 100 < 75) {
                monkey->state = MONKEY_IS_ABOVE;
                monkey->y = 8;
                G_h01_34EA = (G_h01_94BE - monkey->x + 12) % 64;
                monkey->x = monkey->home_x + G_h01_34EA;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        }
        break;
    case MONKEY_IS_ABOVE:
        if (monkey->x < (PLAYER_MIDDLE_X - 64)) {
            monkey->state = MONKEY_IS_AWAY;
            monkey->x = monkey->home_x;
            must_be_drawn = 1;
            is_new_state = 1;
        } else if (monkey->coconut_flies == 0 &&
                   (int)F_h00_463E() % 100 < G_h01_131A[2]) {
            monkey->state = MONKEY_THROWS_DOWN;
            G_h01_7A92 = number;
            monkey->coconut_flies = 1;
            monkey->coconut_falls = 3;
            monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 8;
            monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 28;
            must_be_drawn = 1;
            is_new_state = 1;
        }
        break;
    case MONKEY_THROWS_DOWN:
        if (monkey->countdown == 0)
            goto throw_down;
        goto throw_down_done;
    throw_down:
        if (is_at_end) {
            monkey->state = MONKEY_IS_AWAY;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 2)
                F_h00_57D2(96);
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    throw_down_done:
        break;
    case MONKEY_CLIMBS_DOWN:
        if (monkey->countdown == 0)
            goto climb_down;
        goto climb_down_done;
    climb_down:
        if (is_at_end) {
            monkey->y += 12;
            if (monkey->y > 80) {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 28 < G_h01_94C0 + 32) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    climb_down_done:
        break;
    case MONKEY_CLIMBS_UP:
        if (monkey->countdown == 0)
            goto climb_up;
        goto climb_up_done;
    climb_up:
        if (is_at_end) {
            monkey->y -= 12;
            if (monkey->y < 16) {
                monkey->state = MONKEY_IS_AWAY;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 32 > G_h01_94C0 + 32 || monkey->x < G_h01_94BE) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            F_h11_4474(OF_MONKEY, &monkey->animation);
        }
    climb_up_done:
        break;
    case MONKEY_WAITS:
        if (monkey->countdown <= 0) {
            if ((int)F_h00_463E() % 100 < G_h01_131A[0]) {
                if (monkey->coconut_flies == 0 && (PLAYER_MIDDLE_X) <= monkey->x) {
                    monkey->state = MONKEY_THROWS;
                    G_h01_1320 = 1;
                    must_be_drawn = 1;
                    is_new_state = 1;
                    G_h01_7A92 = number;
                    G_h01_A14E = 0;
                    monkey->coconut_flies = 1;
                    monkey->coconut_falls = 0;
                    monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 44;
                    monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 22;
                }
            } else if ((int)F_h00_463E() % 100 < G_h01_131A[1]) {
                if (F_h11_25D6(monkey->x - 32, PLAYER_MIDDLE_X, monkey->x + 32) != 0 ||
                    monkey->x < G_h01_94BE) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 < G_h01_94C0 && monkey->y < 80) {
                    monkey->state = MONKEY_CLIMBS_DOWN;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 > G_h01_94C0 + 32) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                }
            }
        }
        break;
    case MONKEY_THROWS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 1 && G_h01_1320 != 0) {
                F_h00_57D2(96);
                G_h01_1320 = 0;
                F_h11_4474(OF_MONKEY, &monkey->animation);
            } else {
                F_h11_4474(OF_MONKEY, &monkey->animation);
            }
        }
        break;
    case MONKEY_LAUGHS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else
            F_h11_4474(OF_MONKEY, &monkey->animation);
        break;
    }
    if (G_h01_8A3C != 0 || must_be_drawn)
        F_h11_2E26(number, OF_MONKEY_BACKGROUND);
    if (is_new_state)
        F_h11_41F6(OF_MONKEY, &monkey->animation, monkey->state, monkey->x, monkey->y);
    if (monkey->countdown <= 0)
        monkey->countdown = G_h01_34E8;
}
