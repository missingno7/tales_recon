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
extern int F_h00_34E0();
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define BALLOON 17
#define PIANO 20
#define REFRIGERATOR 22
#define ANVIL 24
#define SAUCER 29
#define ROCKET 32
#define WHALE 46
#define POWER_LINES 52
struct Segment {
    int ground;
    int first_object;
};
struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern float G_h01_5E34;
extern float G_h01_5E38;
extern char G_h01_0A8A;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_55A4;
extern struct Sprite G_h01_55DA;
extern struct Sprite G_h01_5610;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56B2;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_571E;
extern struct Sprite G_h01_5754;
extern struct Sprite G_h01_578A;
extern struct Sprite G_h01_5646;
extern struct Sprite G_h01_5BFC;
extern struct Sprite G_h01_5BC6;
extern struct Sprite G_h01_5B24;
extern struct Sprite G_h01_5A4C;
extern struct Sprite G_h01_5A82;
extern struct Sprite G_h01_5AB8;
extern struct Sprite G_h01_59E0;
extern struct Sprite G_h01_5A16;
extern struct Sprite G_h01_589C;
extern struct Sprite G_h01_5908;

/* The things that act by themselves: a balloon drops its load over the plane, a rocket starts from below, a
 * whale spouts and a saucer catches the plane in its beam. */
F_h05_1EFC(segment_index)
int segment_index;
{
    long unused;
    struct FlightObject *object;
    struct Sprite *broken_load;
    struct Sprite *load;
    int distance;
    int load_y;
    long unused_too;

    if (G_h01_5E64[segment_index].first_object == -1)
        return;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case BALLOON:
            G_h01_55A4.x = object->x;
            distance = object->y + object->height;
            if (G_h01_5E38 > (distance + 6))
                object->y++;
            else if (G_h01_5E38 < (distance - 6))
                object->y--;
            G_h01_55A4.y = object->y;
            F_h00_34E0(&G_h01_55A4);
            distance = (int)(G_h01_5E34 - object->x);
            load_y = object->y + object->height;
            if (object->state == 0 && distance > -100 && distance < 100 && G_h01_5E38 > load_y) {
                if (object[2].height + 12 < 160 - object[2].height) {
                    object[2].type = 2;
                    object->state = 1;
                    object[1].state = 2;
                }
            }
            if (object[2].state == PIANO) {
                load = &G_h01_567C;
                broken_load = &G_h01_56B2;
            } else if (object[2].state == REFRIGERATOR) {
                load = &G_h01_56E8;
                broken_load = &G_h01_571E;
            } else if (object[2].state == ANVIL) {
                load = &G_h01_5754;
                broken_load = &G_h01_5754;
            } else {
                load = &G_h01_578A;
                broken_load = &G_h01_578A;
            }
            switch (object->state) {
            case 0:
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                break;
            case 1:
                G_h01_5610.y =
                    G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_5610.x = G_h01_55A4.x + 16;
                load->x = G_h01_55A4.x + 8;
                object[2].y = G_h01_5610.y + 4;
                load->y = object[2].y;
                F_h00_34E0(load);
                F_h00_34E0(&G_h01_5610);
                if (--object[1].state == 0) {
                    F_h00_57D2(51);
                    object->state = 2;
                }
                break;
            case 2:
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                object[2].y = object[2].y + ++object[2].type;
                if (object[2].y > 160 - object[2].height) {
                    object[2].y = 160 - (object[2].height >> 1);
                    if (G_h01_5E64[segment_index].ground < 12) {
                        if (object[2].state == REFRIGERATOR)
                            object[2].y -= 4;
                        else if (object[2].state == PIANO)
                            object[2].y -= 5;
                        load->x = G_h01_55A4.x + 8;
                        load->y = object[2].y;
                        F_h00_34E0(load);
                        F_h00_34E0(&G_h01_55DA);
                        if (object[2].state == REFRIGERATOR)
                            object[2].y += 4;
                        else if (object[2].state == PIANO)
                            object[2].y += 5;
                        object[1].state = 8;
                        if (object[2].state == PIANO)
                            F_h00_57D2(40);
                        else if (object[2].state == REFRIGERATOR)
                            F_h00_57D2(41);
                        else if (object[2].state == ANVIL)
                            F_h00_57D2(56);
                        else
                            F_h00_57D2(52);
                        object->state = 3;
                        break;
                    }
                    if (object[2].state == PIANO)
                        object[2].y -= 5;
                    object[1].state = 2;
                    object->state = 4;
                }
                load->x = G_h01_55A4.x + 8;
                load->y = object[2].y;
                F_h00_34E0(load);
                F_h00_34E0(&G_h01_55DA);
                break;
            case 3:
                if (object[1].state > 5) {
                    broken_load->x = G_h01_55A4.x + 8;
                    broken_load->y = object[2].y - 2;
                    F_h00_34E0(broken_load);
                }
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object->state = 0;
                }
                break;
            case 4:
                F_h00_57D2(58);
                G_h01_5C32.x = G_h01_55A4.x - 12;
                G_h01_5C32.y = 160 - G_h01_5C32.frame_rows;
                F_h00_34E0(&G_h01_5C32);
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object[1].state = 5;
                    object->state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case ROCKET:
            if (object->state == 0 && object[-1].timer == 3)
                object[-1].timer = 0;
            G_h01_5BFC.x = object[-1].x;
            G_h01_5BFC.y = object[-1].y;
            if (--object[-1].state == 0 && object[-1].timer < 2) {
                object[-1].state = 3;
                object[-1].timer++;
            }
            if (object[-1].state <= 0)
                object[-1].state = 3;
            G_h01_5BFC.frame = object[-1].timer;
            F_h00_34E0(&G_h01_5BFC);
            distance = (int)(G_h01_5E34 - (float)object[-1].x);
            if (distance < -128 || distance > 128 || G_h01_5E38 > 134) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0 && object[-1].timer == 2) {
                F_h00_57D2(42);
                object[-1].timer = 3;
                object->state = 1;
                object->y = 144;
                object->timer = 2;
            } else if (object->state == 3 && object->timer > 2) {
                object->timer = 0;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < 0) {
                object[-1].timer = 0;
                object->y = 144;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < G_h01_5E38 && object->state < 3) {
                F_h00_57D2(49);
                object[-1].timer = 0;
                object->state = 3;
                object->timer = 0;
            }
            switch (object->state) {
            case 1:
                G_h01_5646.frame = 0;
                G_h01_5646.x = object->x;
                G_h01_5646.y = object->y;
                object->y = object->y - 7;
                F_h00_34E0(&G_h01_5646);
                if (--object->timer == 0) {
                    object->timer = 2;
                    object->state = 2;
                }
                break;
            case 2:
                G_h01_5646.frame = 1;
                G_h01_5646.x = object->x;
                G_h01_5646.y = object->y;
                object->y = object->y - 7;
                F_h00_34E0(&G_h01_5646);
                if (--object->timer == 0) {
                    object->timer = 3;
                    object->state = 1;
                }
                break;
            case 3:
            case 4:
            case 5:
                if (object->state == 3)
                    object->timer++;
                G_h01_5BC6.frame = object->state - 3;
                G_h01_5BC6.x = object->x;
                G_h01_5BC6.y = object->y;
                F_h00_34E0(&G_h01_5BC6);
                object->state = object->state + 1;
                if (object->state > 5) {
                    object->state = 3;
                }
                break;
            default:
                break;
            }
            break;
        case WHALE:
            distance = (int)(G_h01_5E34 - object->x);
            if (G_h01_5E38 <
                    (160 - (G_h01_5A16.frame_rows + G_h01_5AB8.frame_rows)) ||
                distance < -120 || distance > 120) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0) {
                object->state = 1;
                object[1].state = 1;
                {
                    object++;
                    continue;
                }
            }
            if (distance < -128 || distance > 128) {
                if (object->state < 6) {
                    object->state = 6;
                    object[1].state = 8;
                }
            }
            switch (object->state) {
            case 1:
                G_h01_5A4C.x = object->x;
                G_h01_5A4C.y = object->y;
                F_h00_34E0(&G_h01_5A4C);
                if (--object[1].state == 0) {
                    object->state = 2;
                    object[1].state = 2;
                }
                break;
            case 2:
                G_h01_5A82.x = object->x;
                G_h01_5A82.y = object->y;
                F_h00_34E0(&G_h01_5A82);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 2;
                }
                break;
            case 3:
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    F_h00_57D2(55);
                    object->state = 4;
                    object[1].state = 6;
                }
                break;
            case 4:
                G_h01_59E0.x = object->x;
                G_h01_59E0.y = object->y - G_h01_59E0.frame_rows;
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_59E0);
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    object->state = 5;
                    object[1].state = 8;
                }
                break;
            case 5:
                G_h01_5A16.x = object->x;
                G_h01_5A16.y = object->y - G_h01_5A16.frame_rows;
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_5A16);
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 6;
                }
                break;
            case 6:
                G_h01_5A82.x = object->x;
                G_h01_5A82.y = object->y;
                F_h00_34E0(&G_h01_5A82);
                if (--object[1].state == 0) {
                    object->state = 7;
                    object[1].state = 5;
                }
                break;
            case 7:
                G_h01_5A4C.x = object->x;
                G_h01_5A4C.y = object->y;
                F_h00_34E0(&G_h01_5A4C);
                if (--object[1].state == 0) {
                    object->state = 0;
                    object[1].state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case SAUCER:
            distance = object->y + object->height;
            if (G_h01_5E38 > (distance + 6))
                object->y += 2;
            else if (G_h01_5E38 < (distance - 6))
                object->y -= 2;
            distance = 176 - G_h01_5908.frame_rows - object->height;
            if (object->y < -52)
                object->y = -52;
            else if (object->y > distance)
                object->y = distance;
            G_h01_589C.x = object->x;
            G_h01_589C.y = object->y;
            F_h00_34E0(&G_h01_589C);
            G_h01_5908.x = G_h01_589C.x + 7;
            object[1].x = G_h01_5908.x;
            G_h01_5908.y = G_h01_589C.y + G_h01_589C.frame_rows - 11;
            object[1].y = G_h01_5908.y;
            if ((G_h01_5E38 > G_h01_5908.y &&
                 G_h01_5E38 < (G_h01_5908.y + G_h01_5908.frame_rows) &&
                 G_h01_5E34 < (object->width + G_h01_589C.x + 16) &&
                 G_h01_5E34 > (G_h01_589C.x - 16) && F_h00_463E() % 100 > 5) ||
                G_h01_0A8A > 0) {
                F_h00_34E0(&G_h01_5908);
                object[1].state = 1;
                if (G_h01_0A8A == 0)
                    G_h01_0A8A = 10;
                else
                    G_h01_0A8A--;
            } else {
                object[1].state = 0;
            }
            break;
        case POWER_LINES:
            G_h01_5B24.x = object->x;
            G_h01_5B24.y = object->y;
            F_h00_34E0(&G_h01_5B24);
            break;
        default:
            break;
        }
        object++;
    }
}
