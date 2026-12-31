/* ov05_F_131C: per-frame column sweep over the record table; float math through m.lib FFP. */
struct Pos { int x; int y; };
struct Entry { int f0; int index; };
struct Obj14 {
    unsigned char id;
    char f1;
    int x;
    int w4;
    char f6[4];
    int w10;
    char b12;
    char b13;
};
extern int plane_first_visible_segment;
extern int plane_current_segment;
extern float plane_speed;
extern long screen_rast_port;
extern long active_screen_bitmap;
extern long plane_object_bitmaps[17];
extern struct Entry G_h01_5E64[16];
extern struct Obj14 G_h01_606C[16];
extern struct Pos *G_h01_55A0;
extern struct Pos *G_h01_5898;
extern char G_h01_58D2;
extern char G_h01_5B5A;
extern int G_h01_5C32;
extern int G_h01_5C68;
extern int G_h01_5C6A;
extern int G_h01_5CD4;
extern int G_h01_5CD6;
extern char G_h01_5D08;
extern int G_h01_5D0A;
extern int G_h01_5D0C;
extern char G_h01_5D3E;
extern int G_h01_5D76;
extern int G_h01_5D78;
extern char plane_races_rival;
extern char G_h01_5E59;
extern int plane_heading;
extern int plane_course_segments;
extern int plane_scroll_offset;
extern int plane_rival_segment;
extern int G_h01_5E54;
extern float plane_screen_x;
extern float plane_screen_y;
extern int SetRast();
extern int BltBitMap();
extern int draw_masked_sprite();
extern int plane_draw_flight_progress();
extern int plane_update_segment_actors();
extern int plane_draw_and_check_segment_objects();

recovered(p)
char *p;
{
    int i;
    int flag;
    int x;
    int k;
    int a;
    int c;
    int e;
    int j;
    int aux;
    struct Obj14 *q;
    long obj;
    struct Entry *ent;

    flag = 0;
    SetRast(screen_rast_port, 9L);
    plane_draw_flight_progress();
    x = -plane_scroll_offset;
    if (plane_scroll_offset >= 0) {
        i = plane_first_visible_segment;
    } else {
        x -= 80;
        i = plane_first_visible_segment - 1;
    }
    j = i;
    ent = &G_h01_5E64[i];
    while (x < 320) {
        obj = plane_object_bitmaps[ent->f0];
        a = 0;
        x &= 0xfff8;
        c = x;
        e = 80;
        if (x < 0) {
            e = x + 80;
            a = -x;
            c = 0;
        } else if (x > 240) {
            e = 320 - x;
        }
        if (e > 0) {
            if (ent->f0 >= 1 && ent->f0 <= 10)
                BltBitMap(obj, (long)a, 0L, active_screen_bitmap, (long)c, 144L, (long)e, 32L, 192L, 255L, 0L);
            else
                BltBitMap(obj, (long)a, 0L, active_screen_bitmap, (long)c, 160L, (long)e, 16L, 192L, 255L, 0L);
        }
        if (ent->index != -1) {
            q = &G_h01_606C[ent->index];
            while (q->id == i) {
                q->x = x;
                switch (q->b12) {
                case 35:
                case 36:
                    if (e > 0)
                        BltBitMap(G_h01_55A0, (long)a, 0L, active_screen_bitmap, (long)c, (long)q->w4, (long)e, (long)q->w10, 192L, 255L, 0L);
                    break;
                case 28:
                    if (e > 0)
                        BltBitMap(G_h01_5898, (long)a, 0L, active_screen_bitmap, (long)c, (long)q->w4, (long)e, (long)q->w10, 192L, 255L, 0L);
                    break;
                case 32:
                    q->x = q->x + 32;
                    break;
                case 27:
                    q->x = q->x + 40;
                    break;
                default:
                    break;
                }
                q++;
            }
        }
        if (plane_races_rival) {
            if (plane_rival_segment == i) {
                if (i >= plane_course_segments - 3 && G_h01_5C6A < 149)
                    G_h01_5C6A += 5;
                G_h01_5C68 = G_h01_5E54 + x;
                draw_masked_sprite(&G_h01_5C68);
            }
            G_h01_5E54 += 2;
            if (G_h01_5E54 > 79) {
                G_h01_5E54 = 0;
                plane_rival_segment++;
            }
        }
        if (plane_course_segments - 2 == i)
            k = x;
        x += 80;
        if (plane_screen_x < (float)x) {
            if (flag == 0) {
                flag = 1;
                plane_current_segment = i;
            }
        }
        i++;
        ent++;
    }
    while (j < i) {
        plane_update_segment_actors(j);
        if (j == plane_current_segment) {
            if (plane_heading == 0) {
                if (p != &G_h01_5B5A && p != &G_h01_58D2 && p != (char *)&G_h01_5C32) {
                    G_h01_5CD4 = (int)plane_screen_x;
                    G_h01_5CD6 = (int)(plane_screen_y + 9);
                    G_h01_5D08 = G_h01_5E59;
                    draw_masked_sprite(&G_h01_5CD4);
                    if (plane_speed > 3 && plane_speed < 7) {
                        G_h01_5D3E = G_h01_5E59;
                        G_h01_5D0A = (int)(plane_screen_x + -30);
                        G_h01_5D0C = (int)(plane_screen_y + 12);
                        draw_masked_sprite(&G_h01_5D0A);
                    }
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else {
                    draw_masked_sprite(p);
                }
            } else {
                draw_masked_sprite(p);
                if (plane_heading == 1) {
                    G_h01_5D3E = G_h01_5E59;
                    G_h01_5D0A = (int)(plane_screen_x + -28);
                    G_h01_5D0C = (int)(plane_screen_y + 18);
                    draw_masked_sprite(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else if (plane_heading == 2) {
                    G_h01_5D3E = G_h01_5E59;
                    G_h01_5D0A = (int)(plane_screen_x + -28);
                    G_h01_5D0C = (int)(plane_screen_y + 22);
                    draw_masked_sprite(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                }
            }
        }
        plane_draw_and_check_segment_objects(j);
        if (plane_course_segments - 2 == j++) {
            G_h01_5D76 = k + 40;
            G_h01_5D78 = 149;
            draw_masked_sprite(&G_h01_5D76);
        }
    }
}
