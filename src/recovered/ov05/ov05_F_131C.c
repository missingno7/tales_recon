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
extern struct Entry plane_course_segment_types[16];
extern struct Obj14 plane_object_records[16];
extern struct Pos *flight_mountain_bitmap;
extern struct Pos *flight_radio_tower_bitmap;
extern char flight_plane_in_beam_sprite;
extern char flight_crashed_plane_sprite;
extern int flight_water_splash_sprite;
extern int flight_rival_plane_sprite;
extern int flight_rival_plane_sprite_y;
extern int flight_level_plane_sprite;
extern int flight_level_plane_sprite_y;
extern char flight_level_plane_sprite_frame;
extern int flight_exhaust_puff_sprite;
extern int flight_exhaust_puff_sprite_y;
extern char flight_exhaust_puff_sprite_frame;
extern int flight_airport_sign_sprite;
extern int flight_airport_sign_sprite_y;
extern char plane_races_rival;
extern char plane_propeller_frame;
extern int plane_heading;
extern int plane_course_segments;
extern int plane_scroll_offset;
extern int plane_rival_segment;
extern int plane_rival_segment_offset;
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
    ent = &plane_course_segment_types[i];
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
            q = &plane_object_records[ent->index];
            while (q->id == i) {
                q->x = x;
                switch (q->b12) {
                case 35:
                case 36:
                    if (e > 0)
                        BltBitMap(flight_mountain_bitmap, (long)a, 0L, active_screen_bitmap, (long)c, (long)q->w4, (long)e, (long)q->w10, 192L, 255L, 0L);
                    break;
                case 28:
                    if (e > 0)
                        BltBitMap(flight_radio_tower_bitmap, (long)a, 0L, active_screen_bitmap, (long)c, (long)q->w4, (long)e, (long)q->w10, 192L, 255L, 0L);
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
                if (i >= plane_course_segments - 3 && flight_rival_plane_sprite_y < 149)
                    flight_rival_plane_sprite_y += 5;
                flight_rival_plane_sprite = plane_rival_segment_offset + x;
                draw_masked_sprite(&flight_rival_plane_sprite);
            }
            plane_rival_segment_offset += 2;
            if (plane_rival_segment_offset > 79) {
                plane_rival_segment_offset = 0;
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
                if (p != &flight_crashed_plane_sprite && p != &flight_plane_in_beam_sprite && p != (char *)&flight_water_splash_sprite) {
                    flight_level_plane_sprite = (int)plane_screen_x;
                    flight_level_plane_sprite_y = (int)(plane_screen_y + 9);
                    flight_level_plane_sprite_frame = plane_propeller_frame;
                    draw_masked_sprite(&flight_level_plane_sprite);
                    if (plane_speed > 3 && plane_speed < 7) {
                        flight_exhaust_puff_sprite_frame = plane_propeller_frame;
                        flight_exhaust_puff_sprite = (int)(plane_screen_x + -30);
                        flight_exhaust_puff_sprite_y = (int)(plane_screen_y + 12);
                        draw_masked_sprite(&flight_exhaust_puff_sprite);
                    }
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                } else {
                    draw_masked_sprite(p);
                }
            } else {
                draw_masked_sprite(p);
                if (plane_heading == 1) {
                    flight_exhaust_puff_sprite_frame = plane_propeller_frame;
                    flight_exhaust_puff_sprite = (int)(plane_screen_x + -28);
                    flight_exhaust_puff_sprite_y = (int)(plane_screen_y + 18);
                    draw_masked_sprite(&flight_exhaust_puff_sprite);
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                } else if (plane_heading == 2) {
                    flight_exhaust_puff_sprite_frame = plane_propeller_frame;
                    flight_exhaust_puff_sprite = (int)(plane_screen_x + -28);
                    flight_exhaust_puff_sprite_y = (int)(plane_screen_y + 22);
                    draw_masked_sprite(&flight_exhaust_puff_sprite);
                    plane_propeller_frame++;
                    if (plane_propeller_frame > 3)
                        plane_propeller_frame = 0;
                }
            }
        }
        plane_draw_and_check_segment_objects(j);
        if (plane_course_segments - 2 == j++) {
            flight_airport_sign_sprite = k + 40;
            flight_airport_sign_sprite_y = 149;
            draw_masked_sprite(&flight_airport_sign_sprite);
        }
    }
}
