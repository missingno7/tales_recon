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
extern int F_h00_307C();
extern int F_h00_57D2();
#define WATER 12
struct Segment {
    int ground;
    int first_object;
};
extern struct Segment G_h01_5E64[130];
extern int G_h01_5E42;
extern int G_h01_0A82;
extern int G_h01_0A84;
extern int G_h01_5E4C;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern float G_h01_09B2[32];
extern float G_h01_5DAC[32];
extern int G_h01_5E40;
extern int G_h01_5E3E;
extern int G_h01_5E3C;
extern char G_h01_0A89;
extern int G_h01_2F10;
extern int G_h01_2F12;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern char G_h01_0A3A[16];
extern char G_h01_0A4A[16];
extern char G_h01_0A5A[16];
extern char G_h01_0A6A[16];
extern struct Sprite G_h01_544E;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_5C32;
#define LOW_BYTE(value) ((char *)&value)[1]

/* Moves the plane by its speed and heading; climbing costs speed and diving gives it. Returns the sprite to
 * draw: the plane, or the wreck after the second hard landing. */
struct Sprite *F_h05_1860()
{
    struct Sprite *plane;
    int lowest_y;
    float old_x;
    float moved;
    int i;
    int flies_right;

    old_x = G_h01_5E34;
    if (G_h01_0A7E != 0) {
        G_h01_5E34 += G_h01_09B2[G_h01_5E40 * 2] * G_h01_0A7E;
        G_h01_5E38 -= G_h01_09B2[G_h01_5E40 * 2 + 1] * G_h01_0A7E;
    }
    if (G_h01_5E40 > 8 && G_h01_5E40 < 16) {
        G_h01_5E34 += G_h01_5DAC[G_h01_5E40 * 2];
        G_h01_5E38 -= G_h01_5DAC[G_h01_5E40 * 2 + 1];
        if (G_h01_5E40 == 12)
            G_h01_0A7E = G_h01_0A7E + 0.6;
        else
            G_h01_0A7E = G_h01_0A7E + 0.4;
    }
    if (G_h01_5E40 > 0 && G_h01_5E40 < 8) {
        G_h01_5E34 -= G_h01_5DAC[G_h01_5E40 * 2];
        G_h01_5E38 += G_h01_5DAC[G_h01_5E40 * 2 + 1];
        if (G_h01_5E40 == 4)
            G_h01_0A7E = G_h01_0A7E + -0.4;
        else
            G_h01_0A7E = G_h01_0A7E + -0.17;
    }
    if (G_h01_5E40 >= 4 && G_h01_5E40 <= 12) {
        if (G_h01_5E3C > 0 && G_h01_0A7E > 0) {
            G_h01_5E40++;
            if (G_h01_5E40 > 15)
                G_h01_5E40 = 0;
        } else if (G_h01_5E3E > 0 && G_h01_0A7E > 2) {
            G_h01_5E40--;
            if (G_h01_5E40 < 0)
                G_h01_5E40 += 16;
        }
    } else {
        if (G_h01_5E3C > 0 && G_h01_0A7E > 2) {
            G_h01_5E40++;
            if (G_h01_5E40 > 15)
                G_h01_5E40 = 0;
        } else if (G_h01_5E3E > 0 && G_h01_0A7E > 0) {
            G_h01_5E40--;
            if (G_h01_5E40 < 0)
                G_h01_5E40 += 16;
        }
    }

    if (G_h01_0A84 < 2 || G_h01_0A84 > G_h01_5E42 - 2)
        lowest_y = 139;
    else
        lowest_y = 144;
    moved = G_h01_5E34 - old_x;
    G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
    if (G_h01_5E40 > 4 && G_h01_5E40 < 12)
        flies_right = 0;
    else
        flies_right = 1;

    if (G_h01_5E34 > 90 && flies_right != 0 && G_h01_0A84 < G_h01_5E42 - 2) {
        G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
        G_h01_5E34 = 90.0;
    } else if (G_h01_5E34 < 80 && flies_right == 0 && G_h01_0A82 != 0) {
        G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
        G_h01_5E34 = 80.0;
    } else if (G_h01_0A84 == G_h01_5E42 && G_h01_5E34 > 288 &&
               G_h01_0A82 + 3 == G_h01_5E42) {
        G_h01_5E4C = 0;
        G_h01_5E34 = 288.0;
        G_h01_5E40 = 8;
    } else if (G_h01_0A84 == 0 && flies_right == 0 && G_h01_5E34 < 0.0) {
        G_h01_5E34 = 0.0;
        G_h01_5E40 = 0;
        G_h01_5E4C = 0;
    }

    if (G_h01_5E4C > 79) {
        if (G_h01_0A82 + 3 < G_h01_5E42)
            G_h01_0A82++;
        G_h01_5E4C -= 80;
    } else if (G_h01_5E4C < -79) {
        G_h01_5E4C += 80;
        if (G_h01_0A82 > 0)
            G_h01_0A82--;
    }

    if ((G_h01_0A82 + 3 >= G_h01_5E42 && G_h01_5E34 > 80) ||
        (G_h01_0A82 == 0 && G_h01_0A84 < 2 && flies_right == 0))
        G_h01_5E4C = 0;

    if (G_h01_0A7E < 3 && G_h01_5E38 < (float)lowest_y)
        G_h01_5E40 = F_h05_3A9E(G_h01_5E40);
    if (G_h01_5E38 < 0.0) {
        G_h01_5E40 = F_h05_3A9E(G_h01_5E40);
        G_h01_5E38 = 0.0;
    } else if (G_h01_5E38 > (float)lowest_y) {
        if (G_h01_0A84 >= G_h01_5E42 - 1 &&
            (G_h01_5E40 > 12 || G_h01_5E40 == 0)) {
            G_h01_5E40 = 0;
            G_h01_5E38 = (float)lowest_y;
        } else if (G_h01_0A89 > 1) {
            G_h01_0A7E = 0.0;
            G_h01_5E40 = 0;
            G_h01_5E38 = (float)lowest_y;
            plane = &G_h01_5B5A;
            plane->frame = 0;
            plane->x = (int)(G_h01_5E34 + 8);
            plane->y = (int)(G_h01_5E38 + -14);
            if (G_h01_5E64[G_h01_0A84].ground == WATER) {
                F_h00_57D2(58);
                G_h01_5C32.x = (int)(G_h01_5E34 + -24);
                G_h01_5C32.y = 176 - G_h01_5C32.frame_rows - 8;
                for (i = 1; i < 4; i++) {
                    F_h05_131C(&G_h01_5C32);
                    F_h00_307C();
                }
                return plane;
            } else {
                F_h00_57D2(43);
                return plane;
            }
        } else {
            G_h01_0A89++;
            G_h01_5E38 = (float)(lowest_y - 4);
            if (G_h01_5E40 > 11) {
                G_h01_5E40 = 1;
                if (G_h01_0A7E < 4)
                    G_h01_0A7E = 4.0;
            } else if (G_h01_5E40 > 7) {
                G_h01_5E40 = 7;
                if (G_h01_0A7E < 4)
                    G_h01_0A7E = 4.0;
            } else {
                G_h01_5E40 = 5;
                G_h01_0A7E = 5.0;
            }
            F_h00_57D2(66);
        }
    }

    plane = &G_h01_544E;
    plane->frame = LOW_BYTE(G_h01_5E40);
    plane->x = (int)G_h01_5E34;
    plane->y = (int)G_h01_5E38;
    G_h01_2F10 = (int)((float)G_h01_0A4A[G_h01_5E40] + G_h01_5E38);
    G_h01_2F12 =
        (int)((float)G_h01_0A6A[G_h01_5E40] + G_h01_5E38);
    G_h01_2F14 = (int)((float)G_h01_0A3A[G_h01_5E40] + G_h01_5E34);
    G_h01_2F16 =
        (int)((float)G_h01_0A5A[G_h01_5E40] + G_h01_5E34);
    G_h01_5E3E = 0;
    G_h01_5E3C = 0;
    return plane;
}
