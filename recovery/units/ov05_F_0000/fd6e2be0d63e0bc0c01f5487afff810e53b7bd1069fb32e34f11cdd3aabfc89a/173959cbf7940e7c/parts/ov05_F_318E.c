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
extern long G_h01_46E6;
extern unsigned int F_h00_463E();
extern int F_h00_435E();
extern int F_h00_57D2();
#define BALLOON 17
#define SHED_AT_START 26
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define BEAM 31
#define ROCKET 32
#define CLOUD 33
#define OTHER_CLOUD 34
#define MOUNTAIN 35
#define OTHER_MOUNTAIN 36
#define STORM_CLOUD 40
#define OTHER_STORM_CLOUD 41
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define SMALL_SPOUT 44
#define LARGE_SPOUT 45
#define BARN 49
#define POWER_LINES 52
#define WIND_SOCK 58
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
extern int G_h01_5E42;
extern int G_h01_0A84;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern int G_h01_5E40;
extern int G_h01_5E3E;
extern int G_h01_5E3C;
extern int G_h01_2F10;
extern int G_h01_2F12;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern char G_h01_0A88;
extern char G_h01_0A86;
extern char G_h01_0A87;
extern int G_h01_0A7A;
extern int G_h01_0A7C;
extern int G_h01_5E44;
extern int G_h01_5E46;
extern int G_h01_5E48;
extern int G_h01_5E4A;
extern int G_h01_0A8C;
extern int G_h01_0A8E;
extern int G_h01_0A90;
extern char G_h01_5E5A;
extern struct Sprite G_h01_5C68;

/* What the plane touches in its segment. Each object has a smaller outline than its picture. */
F_h05_318E()
{
    int unused_x;
    int unused_y;
    int segment_index;
    int unused;
    struct FlightObject *object;
    int left;
    int right;
    int top;
    int bottom;

    if (G_h01_5E58 && G_h01_5E52 >= G_h01_5E42 &&
        G_h01_5C68.x > 288)
        return 2;
    if (G_h01_0A8C != G_h01_0A84)
        G_h01_0A8C = 0;
    unused_x = (int)(G_h01_5E34 + 16);
    unused_y = (int)(G_h01_5E38 + 16);
    segment_index = G_h01_0A84;
    if (G_h01_5E64[segment_index].first_object == -1)
        return 0;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        if (G_h01_0A7A != 0) {
            if (G_h01_5E40 < 4 || G_h01_5E40 > 12)
                G_h01_5E40 = 0;
            else
                G_h01_5E40 = 8;
            if (G_h01_0A7C == 0) {
                G_h01_0A7A = 0;
                F_h00_57D2(57);
                G_h01_5E5A = 1;
                G_h01_46E6 += 50;
                G_h01_0A7C = 1;
            }
            return 0;
        }
        if (((object->type == SMALL_LIGHTNING || object->type == LARGE_LIGHTNING) && object->state == 0) ||
            ((object - 2)->type == BALLOON && ((object - 2)->state < 1 || (object - 2)->state > 3)) ||
            object->type == SHED_AT_START || object->type == WIND_SOCK) {
            object++;
            continue;
        }
        if ((object->type == SMALL_SPOUT && (object - 1)->state != 4) ||
            (object->type == LARGE_SPOUT && (object - 2)->state != 5)) {
            object++;
            continue;
        }
        if (object->type == BEAM && object->state == 0) {
            object++;
            continue;
        }
        top = object->y;
        bottom = object->y + object->height;
        left = object->x;
        right = object->x + object->width;
        switch (object->type) {
        case BALLOON:
            top += 10;
            left += 4;
            break;
        case STORM_CLOUD:
        case OTHER_STORM_CLOUD:
            bottom -= 5;
            top += 9;
            left += 20;
            right -= 20;
            break;
        case CLOUD:
        case OTHER_CLOUD:
            top += 9;
            left += 20;
            right -= 20;
            bottom += 3;
            break;
        case MOUNTAIN:
        case OTHER_MOUNTAIN:
            if (G_h01_0A7E > 7) {
                left = left + object->timer + 24;
                right = right + object->timer - 24;
            } else {
                left = left + object->timer + 30;
                right = right + object->timer - 30;
            }
            break;
        case RADIO_TOWER:
            if (G_h01_0A7E > 7) {
                left += 25;
                right -= 25;
            } else {
                left += 37;
                right -= 37;
            }
            break;
        case ROCKET:
            left -= 4;
            right += 4;
            break;
        case BEAM:
            left += 6;
            right -= 6;
            bottom -= 10;
            break;
        case SHED_AT_END:
            left += 8;
            top += 10;
            break;
        case POWER_LINES:
            left += 32;
            top += 6;
            break;
        case BARN:
            top += 16;
            bottom = top + 20;
            right = left + 80;
            left += 6;
            break;
        default:
            break;
        }
        if ((object - 2)->type == BALLOON && object->state != 20) {
            left -= 8;
            right += 8;
            top -= 8;
            bottom += 8;
        }
        if (G_h01_2F12 > top && G_h01_2F10 < bottom && G_h01_2F16 > left &&
            G_h01_2F14 < right) {
            if (G_h01_0A8C == G_h01_0A84 &&
                object->type == G_h01_0A8E)
                return 0;
            switch (object->type) {
            case SMALL_LIGHTNING:
            case LARGE_LIGHTNING:
                G_h01_5E38 = 136.0;
                G_h01_5E40 = (F_h00_463E() & 1) ? 8 : 0;
                G_h01_0A90 = 1;
                G_h01_0A8C = segment_index;
                G_h01_0A8E = object->type;
                F_h00_435E();
                G_h01_5E3E = 0;
                G_h01_5E3C = 0;
                return 0;
            case SMALL_SPOUT:
                G_h01_0A88 = 1;
                break;
            case POWER_LINES:
                G_h01_5E44 = object->x + 64;
                G_h01_5E46 = object->y + 8;
                G_h01_5E48 = object->x + 48;
                G_h01_5E4A = object->y + 35;
                G_h01_0A90 = 1;
                G_h01_0A87 = 1;
                return 0;
            case LARGE_SPOUT:
                G_h01_0A88 = 2;
                break;
            case BEAM:
                G_h01_0A86 = 1;
                break;
            case SHED_AT_END:
                G_h01_5E34 = 288.0;
                return 1;
            case CLOUD:
            case OTHER_CLOUD:
            case STORM_CLOUD:
            case OTHER_STORM_CLOUD:
                F_h05_30EE();
                if (G_h01_5E40 > 8 && G_h01_5E40 < 16)
                    G_h01_0A7E = 1.0;
                G_h01_0A90 = 1;
                G_h01_0A8C = segment_index;
                G_h01_0A8E = object->type;
                return 0;
            case RADIO_TOWER:
                G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                F_h00_57D2(53);
                return 0;
            case MOUNTAIN:
            case OTHER_MOUNTAIN:
                G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                F_h00_57D2(50);
                return 0;
            case BARN:
                if (G_h01_2F14 > left && G_h01_2F16 < right) {
                    if (G_h01_2F10 < top) {
                        if (G_h01_5E40 > 8)
                            G_h01_5E40 = 16 - G_h01_5E40;
                        else if (G_h01_5E40 == 0)
                            G_h01_5E40 = 2;
                        else if (G_h01_5E40 == 8)
                            G_h01_5E40 = 6;
                    } else {
                        if (G_h01_5E40 < 4 || G_h01_5E40 > 12)
                            G_h01_5E40 = 0;
                        else
                            G_h01_5E40 = 8;
                    }
                } else {
                    G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                }
                G_h01_0A90 = 1;
                F_h00_57D2(50);
                return 0;
            default:
                F_h00_57D2(66);
                break;
            }
            G_h01_5E40 = F_h00_463E() & 15;
            G_h01_0A8C = segment_index;
            G_h01_0A8E = object->type;
            G_h01_0A90 = 1;
            if (G_h01_5E40 > 8 && G_h01_5E40 < 16)
                G_h01_0A7E = 1.0;
            if (G_h01_5E38 >= 144)
                G_h01_5E40 = 0;
        }
        object++;
    }
    return 0;
}
