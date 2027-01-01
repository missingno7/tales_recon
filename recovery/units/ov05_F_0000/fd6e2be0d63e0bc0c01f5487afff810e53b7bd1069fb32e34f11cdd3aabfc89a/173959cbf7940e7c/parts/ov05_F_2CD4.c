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
#define SHED_AT_START 26
#define SHED_AT_END 27
#define CLOUD 33
#define STORM_CLOUD 40
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define BARN 49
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
extern float G_h01_5E34;
extern int G_h01_2F10;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern int G_h01_0A7A;
extern int G_h01_0A7C;
extern int G_h01_2F1A;
extern int G_h01_2F1C;
extern int G_h01_2F18;
extern struct Sprite G_h01_54C8;
extern struct Sprite G_h01_54FE;
extern struct Sprite G_h01_5D40;
extern struct Sprite G_h01_5AEE;
extern struct Sprite G_h01_5534[2];
extern struct Sprite G_h01_57C0[2];
extern struct Sprite G_h01_582C;
extern struct Sprite G_h01_5862;

F_h05_2CD4(segment_index)
int segment_index;
{
    int unused;
    char picture;
    int distance;
    unsigned int chance;
    struct FlightObject *object;

    if (G_h01_5E64[segment_index].first_object == -1)
        return;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case CLOUD:
            picture = object->state;
            G_h01_5534[picture].x = object->x;
            G_h01_5534[picture].y = object->y;
            F_h00_34E0(&G_h01_5534[picture]);
            break;
        case STORM_CLOUD:
            picture = object->state;
            G_h01_57C0[picture].x = object->x;
            G_h01_57C0[picture].y = object->y;
            F_h00_34E0(&G_h01_57C0[picture]);
            break;
        case SHED_AT_START:
            G_h01_54C8.x = object->x;
            G_h01_54C8.y = object->y;
            F_h00_34E0(&G_h01_54C8);
            break;
        case SHED_AT_END:
            G_h01_54FE.x = object->x;
            G_h01_54FE.y = object->y;
            F_h00_34E0(&G_h01_54FE);
            break;
        case WIND_SOCK:
            if (segment_index == 0)
                G_h01_5D40.x = object->x + 17;
            else
                G_h01_5D40.x = object->x + 62;
            G_h01_5D40.y = object->y;
            if (object->timer++ != 0) {
                object->timer = 0;
            } else {
                G_h01_5D40.frame = object->state;
                object->state = object->state + 1;
            }
            if (object->state > 2)
                object->state = F_h00_463E() % 3;
            F_h00_34E0(&G_h01_5D40);
            break;
        case SMALL_LIGHTNING:
            chance = F_h00_463E() % 100;
            distance = (int)(G_h01_5E34 - (float)object->x);
            if (object->state == 0 && object[1].state == 0 && chance < 10 && distance > -96 &&
                distance < 96) {
                F_h00_57D2(54);
                object->state = object->state + 1;
            } else if (object->state <= 1 && object->state != 0) {
                object->state = object->state + 1;
                G_h01_582C.x = object->x;
                G_h01_582C.y = object->y;
                F_h00_34E0(&G_h01_582C);
            }
            break;
        case LARGE_LIGHTNING:
            if ((object - 1)->state > 1) {
                (object - 1)->state = 0;
                object->state = object->state + 1;
                G_h01_5862.x = object->x;
                G_h01_5862.y = object->y;
                F_h00_34E0(&G_h01_5862);
            } else if (object->state > 0 && object->state < 2) {
                object->state = object->state + 1;
                G_h01_5862.x = object->x;
                G_h01_5862.y = object->y;
                F_h00_34E0(&G_h01_5862);
                if (object->state == 2)
                    object->state = 0;
            }
            break;
        case BARN:
            G_h01_2F1A = object->x;
            G_h01_2F1C = object->x + object->width;
            G_h01_2F18 = object->y + 16;
            if (G_h01_2F10 > G_h01_2F18 + 16 && G_h01_2F14 > G_h01_2F1A &&
                G_h01_2F16 < G_h01_2F1C) {
                G_h01_0A7A = 1;
            } else {
                G_h01_0A7A = 0;
                G_h01_0A7C = 0;
            }
            G_h01_5AEE.x = object->x;
            G_h01_5AEE.y = object->y;
            F_h00_34E0(&G_h01_5AEE);
            break;
        default:
            break;
        }
        object++;
    }
}
