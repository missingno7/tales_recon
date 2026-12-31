/* ov05_F_1EFC: per-frame update of the objects linked from plane_course_segment_objects[idx]; float position math through m.lib FFP. */
struct Lookup { int index; int f2; };
struct Record { char f0[4]; int value; char f6[8]; };
struct Obj {
    unsigned char id;
    char f1;
    int w2;
    int w4;
    char b6;
    char b7;
    int w8;
    int w10;
    char b12;
    char b13;
    char f14[2];
    int w16;
    int w18;
    char f20[7];
    char b27;
    char f28[4];
    int w32;
    char f34[4];
    int w38;
    char b40;
    char b41;
};
extern struct Lookup plane_course_segment_objects[16];
extern struct Record plane_object_records[16];
extern int plane_course_segment_types[1][2];
extern int draw_masked_sprite();
extern int play_sound();
extern unsigned int next_random_number();
extern float plane_screen_x;
extern float plane_screen_y;
extern char G_h01_0A8A;
extern char flight_rocket_sprite_frame;
extern char flight_explosion_sprite_frame;
extern char flight_rocket_launcher_sprite_frame;
extern int flight_balloon_sprite;
extern int flight_balloon_sprite_y;
extern int flight_balloon_sprite_frame_rows;
extern int flight_balloon_basket_sprite;
extern int flight_balloon_basket_sprite_y;
extern int flight_balloon_throwing_basket_sprite;
extern int flight_balloon_throwing_basket_sprite_y;
extern int flight_rocket_sprite;
extern int flight_rocket_sprite_y;
extern int flight_piano_sprite;
extern int flight_broken_piano_sprite;
extern int flight_refrigerator_sprite;
extern int flight_open_refrigerator_sprite;
extern int flight_anvil_sprite;
extern int flight_ten_ton_weight_sprite;
extern int flight_saucer_sprite;
extern int flight_saucer_sprite_y;
extern int flight_saucer_sprite_frame_rows;
extern int flight_saucer_beam_sprite;
extern int flight_saucer_beam_sprite_y;
extern int flight_saucer_beam_sprite_frame_rows;
extern int flight_whale_spout_1_sprite;
extern int flight_whale_spout_1_sprite_y;
extern int flight_whale_spout_1_sprite_frame_rows;
extern int flight_whale_spout_2_sprite;
extern int flight_whale_spout_2_sprite_y;
extern int flight_whale_spout_2_sprite_frame_rows;
extern int flight_whale_1_sprite;
extern int flight_whale_1_sprite_y;
extern int flight_whale_2_sprite;
extern int flight_whale_2_sprite_y;
extern int flight_whale_3_sprite;
extern int flight_whale_3_sprite_y;
extern int flight_whale_3_sprite_frame_rows;
extern int flight_power_lines_sprite;
extern int flight_power_lines_sprite_y;
extern int flight_explosion_sprite;
extern int flight_explosion_sprite_y;
extern int flight_rocket_launcher_sprite;
extern int flight_rocket_launcher_sprite_y;
extern int flight_water_splash_sprite;
extern int flight_water_splash_sprite_y;
extern int flight_water_splash_sprite_frame_rows;

recovered(idx)
int idx;
{
    long lx0;
    struct Obj *p;
    int *q;
    int *r;
    int t0;
    int t1;
    long lx1;

    if (plane_course_segment_objects[idx].index == -1)
        return;
    p = (struct Obj *)&plane_object_records[plane_course_segment_objects[idx].index];
    while (p->id == idx) {
        switch (p->b12) {
        case 17:
            flight_balloon_sprite = p->w2;
            t0 = p->w4 + p->w10;
            if (plane_screen_y > (t0 + 6))
                p->w4++;
            else if (plane_screen_y < (t0 - 6))
                p->w4--;
            flight_balloon_sprite_y = p->w4;
            draw_masked_sprite(&flight_balloon_sprite);
            t0 = (int)(plane_screen_x - p->w2);
            t1 = p->w4 + p->w10;
            if (p->b13 == 0 && t0 > -100 && t0 < 100 && plane_screen_y > t1) {
                if (p->w38 + 12 < 160 - p->w38) {
                    p->b40 = 2;
                    p->b13 = 1;
                    p->b27 = 2;
                }
            }
            if (p->b41 == 20) {
                r = &flight_piano_sprite;
                q = &flight_broken_piano_sprite;
            } else if (p->b41 == 22) {
                r = &flight_refrigerator_sprite;
                q = &flight_open_refrigerator_sprite;
            } else if (p->b41 == 24) {
                r = &flight_anvil_sprite;
                q = &flight_anvil_sprite;
            } else {
                r = &flight_ten_ton_weight_sprite;
                q = &flight_ten_ton_weight_sprite;
            }
            switch (p->b13) {
            case 0:
                flight_balloon_basket_sprite = flight_balloon_sprite + 16;
                p->w18 = flight_balloon_sprite_y + flight_balloon_sprite_frame_rows;
                flight_balloon_basket_sprite_y = p->w18;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                break;
            case 1:
                flight_balloon_throwing_basket_sprite_y = flight_balloon_sprite_y + flight_balloon_sprite_frame_rows;
                flight_balloon_throwing_basket_sprite = flight_balloon_sprite + 16;
                r[0] = flight_balloon_sprite + 8;
                p->w32 = flight_balloon_throwing_basket_sprite_y + 4;
                r[1] = p->w32;
                draw_masked_sprite(r);
                draw_masked_sprite(&flight_balloon_throwing_basket_sprite);
                if (--p->b27 == 0) {
                    play_sound(0x33);
                    p->b13 = 2;
                }
                break;
            case 2:
                flight_balloon_basket_sprite = flight_balloon_sprite + 16;
                p->w18 = flight_balloon_sprite_y + flight_balloon_sprite_frame_rows;
                flight_balloon_basket_sprite_y = p->w18;
                p->w32 = p->w32 + ++p->b40;
                if (p->w32 > 160 - p->w38) {
                    p->w32 = 160 - (p->w38 >> 1);
                    if (plane_course_segment_types[idx][0] < 12) {
                        if (p->b41 == 22)
                            p->w32 -= 4;
                        else if (p->b41 == 20)
                            p->w32 -= 5;
                        r[0] = flight_balloon_sprite + 8;
                        r[1] = p->w32;
                        draw_masked_sprite(r);
                        draw_masked_sprite(&flight_balloon_basket_sprite);
                        if (p->b41 == 22)
                            p->w32 += 4;
                        else if (p->b41 == 20)
                            p->w32 += 5;
                        p->b27 = 8;
                        if (p->b41 == 20)
                            play_sound(0x28);
                        else if (p->b41 == 22)
                            play_sound(0x29);
                        else if (p->b41 == 24)
                            play_sound(0x38);
                        else
                            play_sound(0x34);
                        p->b13 = 3;
                        break;
                    }
                    if (p->b41 == 20)
                        p->w32 -= 5;
                    p->b27 = 2;
                    p->b13 = 4;
                }
                r[0] = flight_balloon_sprite + 8;
                r[1] = p->w32;
                draw_masked_sprite(r);
                draw_masked_sprite(&flight_balloon_basket_sprite);
                break;
            case 3:
                if (p->b27 > 5) {
                    q[0] = flight_balloon_sprite + 8;
                    q[1] = p->w32 - 2;
                    draw_masked_sprite(q);
                }
                flight_balloon_basket_sprite = flight_balloon_sprite + 16;
                p->w18 = flight_balloon_sprite_y + flight_balloon_sprite_frame_rows;
                flight_balloon_basket_sprite_y = p->w18;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                if (--p->b27 == 0) {
                    p->b40 = 0;
                    p->b13 = 0;
                }
                break;
            case 4:
                play_sound(0x3a);
                flight_water_splash_sprite = flight_balloon_sprite - 12;
                flight_water_splash_sprite_y = 160 - flight_water_splash_sprite_frame_rows;
                draw_masked_sprite(&flight_water_splash_sprite);
                flight_balloon_basket_sprite = flight_balloon_sprite + 16;
                p->w18 = flight_balloon_sprite_y + flight_balloon_sprite_frame_rows;
                flight_balloon_basket_sprite_y = p->w18;
                draw_masked_sprite(&flight_balloon_basket_sprite);
                if (--p->b27 == 0) {
                    p->b40 = 0;
                    p->b27 = 5;
                    p->b13 = 0;
                }
                break;
            default:
                break;
            }
            break;
        case 32:
            if (p->b13 == 0 && ((char *)p)[-8] == 3)
                ((char *)p)[-8] = 0;
            flight_rocket_launcher_sprite = *(int *)((char *)p - 12);
            flight_rocket_launcher_sprite_y = *(int *)((char *)p - 10);
            if (--((char *)p)[-1] == 0 && ((char *)p)[-8] < 2) {
                ((char *)p)[-1] = 3;
                ((char *)p)[-8]++;
            }
            if (((char *)p)[-1] <= 0)
                ((char *)p)[-1] = 3;
            flight_rocket_launcher_sprite_frame = ((char *)p)[-8];
            draw_masked_sprite(&flight_rocket_launcher_sprite);
            t0 = (int)(plane_screen_x - (float)*(int *)((char *)p - 12));
            if (t0 < -128 || t0 > 128 || plane_screen_y > 134) {
                if (p->b13 == 0)
                    {
                    p = (struct Obj *)((char *)p + 14);
                    continue;
                }
            }
            if (p->b13 == 0 && ((char *)p)[-8] == 2) {
                play_sound(0x2a);
                ((char *)p)[-8] = 3;
                p->b13 = 1;
                p->w4 = 144;
                p->b6 = 2;
            } else if (p->b13 == 3 && p->b6 > 2) {
                p->b6 = 0;
                p->b13 = 0;
                {
                    p = (struct Obj *)((char *)p + 14);
                    continue;
                }
            }
            if (p->w4 < 0) {
                ((char *)p)[-8] = 0;
                p->w4 = 144;
                p->b13 = 0;
                {
                    p = (struct Obj *)((char *)p + 14);
                    continue;
                }
            }
            if (p->w4 < plane_screen_y && p->b13 < 3) {
                play_sound(0x31);
                ((char *)p)[-8] = 0;
                p->b13 = 3;
                p->b6 = 0;
            }
            switch (p->b13) {
            case 1:
                flight_rocket_sprite_frame = 0;
                flight_rocket_sprite = p->w2;
                flight_rocket_sprite_y = p->w4;
                p->w4 = p->w4 - 7;
                draw_masked_sprite(&flight_rocket_sprite);
                if (--p->b6 == 0) {
                    p->b6 = 2;
                    p->b13 = 2;
                }
                break;
            case 2:
                flight_rocket_sprite_frame = 1;
                flight_rocket_sprite = p->w2;
                flight_rocket_sprite_y = p->w4;
                p->w4 = p->w4 - 7;
                draw_masked_sprite(&flight_rocket_sprite);
                if (--p->b6 == 0) {
                    p->b6 = 3;
                    p->b13 = 1;
                }
                break;
            case 3:
            case 4:
            case 5:
                if (p->b13 == 3)
                    p->b6++;
                flight_explosion_sprite_frame = p->b13 - 3;
                flight_explosion_sprite = p->w2;
                flight_explosion_sprite_y = p->w4;
                draw_masked_sprite(&flight_explosion_sprite);
                p->b13 = p->b13 + 1;
                if (p->b13 > 5) {
                    p->b13 = 3;
                }
                break;
            default:
                break;
            }
            break;
        case 46:
            t0 = (int)(plane_screen_x - p->w2);
            if (plane_screen_y < (160 - (flight_whale_spout_2_sprite_frame_rows + flight_whale_3_sprite_frame_rows)) || t0 < -120 || t0 > 120) {
                if (p->b13 == 0)
                    {
                    p = (struct Obj *)((char *)p + 14);
                    continue;
                }
            }
            if (p->b13 == 0) {
                p->b13 = 1;
                p->b27 = 1;
                {
                    p = (struct Obj *)((char *)p + 14);
                    continue;
                }
            }
            if (t0 < -128 || t0 > 128) {
                if (p->b13 < 6) {
                    p->b13 = 6;
                    p->b27 = 8;
                }
            }
            switch (p->b13) {
            case 1:
                flight_whale_1_sprite = p->w2;
                flight_whale_1_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_1_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 2;
                    p->b27 = 2;
                }
                break;
            case 2:
                flight_whale_2_sprite = p->w2;
                flight_whale_2_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_2_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 3;
                    p->b27 = 2;
                }
                break;
            case 3:
                flight_whale_3_sprite = p->w2;
                flight_whale_3_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--p->b27 == 0) {
                    play_sound(0x37);
                    p->b13 = 4;
                    p->b27 = 6;
                }
                break;
            case 4:
                flight_whale_spout_1_sprite = p->w2;
                flight_whale_spout_1_sprite_y = p->w4 - flight_whale_spout_1_sprite_frame_rows;
                flight_whale_3_sprite = p->w2;
                flight_whale_3_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_spout_1_sprite);
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 5;
                    p->b27 = 8;
                }
                break;
            case 5:
                flight_whale_spout_2_sprite = p->w2;
                flight_whale_spout_2_sprite_y = p->w4 - flight_whale_spout_2_sprite_frame_rows;
                flight_whale_3_sprite = p->w2;
                flight_whale_3_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_spout_2_sprite);
                draw_masked_sprite(&flight_whale_3_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 3;
                    p->b27 = 6;
                }
                break;
            case 6:
                flight_whale_2_sprite = p->w2;
                flight_whale_2_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_2_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 7;
                    p->b27 = 5;
                }
                break;
            case 7:
                flight_whale_1_sprite = p->w2;
                flight_whale_1_sprite_y = p->w4;
                draw_masked_sprite(&flight_whale_1_sprite);
                if (--p->b27 == 0) {
                    p->b13 = 0;
                    p->b27 = 0;
                }
                break;
            default:
                break;
            }
            break;
        case 29:
            t0 = p->w4 + p->w10;
            if (plane_screen_y > (t0 + 6))
                p->w4 += 2;
            else if (plane_screen_y < (t0 - 6))
                p->w4 -= 2;
            t0 = 176 - flight_saucer_beam_sprite_frame_rows - p->w10;
            if (p->w4 < -52)
                p->w4 = -52;
            else if (p->w4 > t0)
                p->w4 = t0;
            flight_saucer_sprite = p->w2;
            flight_saucer_sprite_y = p->w4;
            draw_masked_sprite(&flight_saucer_sprite);
            flight_saucer_beam_sprite = flight_saucer_sprite + 7;
            p->w16 = flight_saucer_beam_sprite;
            flight_saucer_beam_sprite_y = flight_saucer_sprite_y + flight_saucer_sprite_frame_rows - 11;
            p->w18 = flight_saucer_beam_sprite_y;
            if ((plane_screen_y > flight_saucer_beam_sprite_y
                 && plane_screen_y < (flight_saucer_beam_sprite_y + flight_saucer_beam_sprite_frame_rows)
                 && plane_screen_x < (p->w8 + flight_saucer_sprite + 16)
                 && plane_screen_x > (flight_saucer_sprite - 16)
                 && next_random_number() % 100 > 5)
                || G_h01_0A8A > 0) {
                draw_masked_sprite(&flight_saucer_beam_sprite);
                p->b27 = 1;
                if (G_h01_0A8A == 0)
                    G_h01_0A8A = 10;
                else
                    G_h01_0A8A--;
            } else {
                p->b27 = 0;
            }
            break;
        case 52:
            flight_power_lines_sprite = p->w2;
            flight_power_lines_sprite_y = p->w4;
            draw_masked_sprite(&flight_power_lines_sprite);
            break;
        default:
            break;
        }
        p = (struct Obj *)((char *)p + 14);
    }
}
