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
extern long G_h01_46CA;
extern long G_h01_46D2;
extern int F_h00_34E0();
extern int F_h00_8A46();
extern int F_h00_8BC8();
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define ROCKET 32
#define MOUNTAIN 35
#define OTHER_MOUNTAIN 36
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
struct Size {
    int width, height;
};
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern long G_h01_5484[17];
extern int G_h01_5E42;
extern int G_h01_0A82;
extern int G_h01_0A84;
extern int G_h01_5E4C;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern int G_h01_5E40;
extern char G_h01_5E59;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern int G_h01_5E54;
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_5CD4;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_58D2;
extern struct Sprite G_h01_5D0A;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_5C68;
extern struct Sprite G_h01_5D76;

/* Draws the ground and everything over it, and moves what moves by itself: the rival and the objects. */
F_h05_131C(plane)
struct Sprite *plane;
{
    int i;
    int found_plane;
    int segment_x;
    int end_x;
    int skipped;
    int screen_x;
    int width;
    int segment;
    int unused;
    struct FlightObject *object;
    long ground_bitmap;
    struct Segment *entry;

    found_plane = 0;
    F_h00_8BC8(G_h01_46CA, 9L);
    F_h05_3836();
    segment_x = -G_h01_5E4C;
    if (G_h01_5E4C >= 0) {
        i = G_h01_0A82;
    } else {
        segment_x -= 80;
        i = G_h01_0A82 - 1;
    }
    segment = i;
    entry = &G_h01_5E64[i];
    while (segment_x < 320) {
        ground_bitmap = G_h01_5484[entry->ground];
        skipped = 0;
        segment_x &= -8;
        screen_x = segment_x;
        width = 80;
        if (segment_x < 0) {
            width = segment_x + 80;
            skipped = -segment_x;
            screen_x = 0;
        } else if (segment_x > 240) {
            width = 320 - segment_x;
        }
        if (width > 0) {
            if (entry->ground >= 1 && entry->ground <= 10)
                F_h00_8A46(ground_bitmap, (long)skipped, 0L, G_h01_46D2, (long)screen_x, 144L,
                          (long)width, 32L, 192L, 255L, 0L);
            else
                F_h00_8A46(ground_bitmap, (long)skipped, 0L, G_h01_46D2, (long)screen_x, 160L,
                          (long)width, 16L, 192L, 255L, 0L);
        }
        if (entry->first_object != -1) {
            object = &G_h01_606C[entry->first_object];
            while (object->segment == i) {
                object->x = segment_x;
                switch (object->type) {
                case MOUNTAIN:
                case OTHER_MOUNTAIN:
                    if (width > 0)
                        F_h00_8A46(G_h01_55A0, (long)skipped, 0L, G_h01_46D2,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case RADIO_TOWER:
                    if (width > 0)
                        F_h00_8A46(G_h01_5898, (long)skipped, 0L, G_h01_46D2,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case ROCKET:
                    object->x = object->x + 32;
                    break;
                case SHED_AT_END:
                    object->x = object->x + 40;
                    break;
                default:
                    break;
                }
                object++;
            }
        }
        if (G_h01_5E58) {
            if (G_h01_5E52 == i) {
                if (i >= G_h01_5E42 - 3 && G_h01_5C68.y < 149)
                    G_h01_5C68.y += 5;
                G_h01_5C68.x = G_h01_5E54 + segment_x;
                F_h00_34E0(&G_h01_5C68);
            }
            G_h01_5E54 += 2;
            if (G_h01_5E54 > 79) {
                G_h01_5E54 = 0;
                G_h01_5E52++;
            }
        }
        if (G_h01_5E42 - 2 == i)
            end_x = segment_x;
        segment_x += 80;
        if (G_h01_5E34 < (float)segment_x) {
            if (found_plane == 0) {
                found_plane = 1;
                G_h01_0A84 = i;
            }
        }
        i++;
        entry++;
    }
    while (segment < i) {
        F_h05_1EFC(segment);
        if (segment == G_h01_0A84) {
            if (G_h01_5E40 == 0) {
                if (plane != &G_h01_5B5A && plane != &G_h01_58D2 &&
                    plane != &G_h01_5C32) {
                    G_h01_5CD4.x = (int)G_h01_5E34;
                    G_h01_5CD4.y = (int)(G_h01_5E38 + 9);
                    G_h01_5CD4.frame = G_h01_5E59;
                    F_h00_34E0(&G_h01_5CD4);
                    if (G_h01_0A7E > 3 && G_h01_0A7E < 7) {
                        G_h01_5D0A.frame = G_h01_5E59;
                        G_h01_5D0A.x = (int)(G_h01_5E34 + -30);
                        G_h01_5D0A.y = (int)(G_h01_5E38 + 12);
                        F_h00_34E0(&G_h01_5D0A);
                    }
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else {
                    F_h00_34E0(plane);
                }
            } else {
                F_h00_34E0(plane);
                if (G_h01_5E40 == 1) {
                    G_h01_5D0A.frame = G_h01_5E59;
                    G_h01_5D0A.x = (int)(G_h01_5E34 + -28);
                    G_h01_5D0A.y = (int)(G_h01_5E38 + 18);
                    F_h00_34E0(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else if (G_h01_5E40 == 2) {
                    G_h01_5D0A.frame = G_h01_5E59;
                    G_h01_5D0A.x = (int)(G_h01_5E34 + -28);
                    G_h01_5D0A.y = (int)(G_h01_5E38 + 22);
                    F_h00_34E0(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                }
            }
        }
        F_h05_2CD4(segment);
        if (G_h01_5E42 - 2 == segment++) {
            G_h01_5D76.x = end_x + 40;
            G_h01_5D76.y = 149;
            F_h00_34E0(&G_h01_5D76);
        }
    }
}
