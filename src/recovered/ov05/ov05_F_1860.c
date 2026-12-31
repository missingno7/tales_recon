/* ov05_F_1860: per-frame float state machine over plane_screen_x/5E38 and the 0A7E gain; returns one of two record pointers. */
struct Blob {
    int w0;
    int w2;
    char f4[48];
    char b52;
};
extern struct Blob G_h01_5B5A;
extern struct Blob G_h01_544E;
extern float plane_heading_vectors[32];
extern float G_h01_5DAC[32];
extern char plane_heading_left_collision_offsets[16];
extern char plane_heading_top_collision_offsets[16];
extern char plane_heading_right_collision_offsets[16];
extern char plane_heading_bottom_collision_offsets[16];
extern float plane_speed;
extern char G_h01_0A89;
extern int plane_first_visible_segment;
extern int plane_current_segment;
extern int G_h01_2F10;
extern int G_h01_2F12;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern int G_h01_5C32;
extern int G_h01_5C34;
extern int G_h01_5C38;
extern float plane_screen_x;
extern float plane_screen_y;
extern int G_h01_5E3C;
extern int G_h01_5E3E;
extern int plane_heading;
extern char G_h01_5E41;
extern int plane_course_segments;
extern int plane_scroll_offset;
extern int G_h01_5E64[1][2];
extern int switch_display_buffer();
extern int play_sound();
extern int plane_draw_scrolling_frame();
extern int F_h05_3A9E();

struct Blob *recovered()
{
    struct Blob *p;
    int t;
    float fa;
    float fb;
    int i;
    int flag;

    fa = plane_screen_x;
    if (plane_speed != 0) {
        plane_screen_x += plane_heading_vectors[plane_heading * 2] * plane_speed;
        plane_screen_y -= plane_heading_vectors[plane_heading * 2 + 1] * plane_speed;
    }
    if (plane_heading > 8 && plane_heading < 16) {
        plane_screen_x += G_h01_5DAC[plane_heading * 2];
        plane_screen_y -= G_h01_5DAC[plane_heading * 2 + 1];
        if (plane_heading == 12)
            plane_speed = plane_speed + 0.6;
        else
            plane_speed = plane_speed + 0.4;
    }
    if (plane_heading > 0 && plane_heading < 8) {
        plane_screen_x -= G_h01_5DAC[plane_heading * 2];
        plane_screen_y += G_h01_5DAC[plane_heading * 2 + 1];
        if (plane_heading == 4)
            plane_speed = plane_speed + -0.4;
        else
            plane_speed = plane_speed + -0.17;
    }
    if (plane_heading >= 4 && plane_heading <= 12) {
        if (G_h01_5E3C > 0 && plane_speed > 0) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (G_h01_5E3E > 0 && plane_speed > 2) {
            plane_heading--;
            if (plane_heading < 0)
                plane_heading += 16;
        }
    } else {
        if (G_h01_5E3C > 0 && plane_speed > 2) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (G_h01_5E3E > 0 && plane_speed > 0) {
            plane_heading--;
            if (plane_heading < 0)
                plane_heading += 16;
        }
    }

    if (plane_current_segment < 2 || plane_current_segment > plane_course_segments - 2)
        t = 0x8b;
    else
        t = 0x90;
    fb = plane_screen_x - fa;
    plane_scroll_offset = (int)((float)plane_scroll_offset + fb);
    if (plane_heading > 4 && plane_heading < 12)
        flag = 0;
    else
        flag = 1;

    if (plane_screen_x > 90 && flag != 0 && plane_current_segment < plane_course_segments - 2) {
        plane_scroll_offset = (int)((float)plane_scroll_offset + fb);
        plane_screen_x = 90.0;
    } else if (plane_screen_x < 80 && flag == 0 && plane_first_visible_segment != 0) {
        plane_scroll_offset = (int)((float)plane_scroll_offset + fb);
        plane_screen_x = 80.0;
    } else if (plane_current_segment == plane_course_segments && plane_screen_x > 288 && plane_first_visible_segment + 3 == plane_course_segments) {
        plane_scroll_offset = 0;
        plane_screen_x = 288.0;
        plane_heading = 8;
    } else if (plane_current_segment == 0 && flag == 0 && plane_screen_x < 0.0) {
        plane_screen_x = 0.0;
        plane_heading = 0;
        plane_scroll_offset = 0;
    }

    if (plane_scroll_offset > 79) {
        if (plane_first_visible_segment + 3 < plane_course_segments)
            plane_first_visible_segment++;
        plane_scroll_offset -= 80;
    } else if (plane_scroll_offset < -79) {
        plane_scroll_offset += 80;
        if (plane_first_visible_segment > 0)
            plane_first_visible_segment--;
    }

    if ((plane_first_visible_segment + 3 >= plane_course_segments && plane_screen_x > 80) || (plane_first_visible_segment == 0 && plane_current_segment < 2 && flag == 0))
        plane_scroll_offset = 0;

    if (plane_speed < 3 && plane_screen_y < (float)t)
        plane_heading = F_h05_3A9E(plane_heading);
    if (plane_screen_y < 0.0) {
        plane_heading = F_h05_3A9E(plane_heading);
        plane_screen_y = 0.0;
    } else if (plane_screen_y > (float)t) {
        if (plane_current_segment >= plane_course_segments - 1 && (plane_heading > 12 || plane_heading == 0)) {
            plane_heading = 0;
            plane_screen_y = (float)t;
        } else if (G_h01_0A89 > 1) {
            plane_speed = 0.0;
            plane_heading = 0;
            plane_screen_y = (float)t;
            p = &G_h01_5B5A;
            p->b52 = 0;
            p->w0 = (int)(plane_screen_x + 8);
            p->w2 = (int)(plane_screen_y + -14);
            if (G_h01_5E64[plane_current_segment][0] == 12) {
                play_sound(0x3a);
                G_h01_5C32 = (int)(plane_screen_x + -24);
                G_h01_5C34 = 0xb0 - G_h01_5C38 - 8;
                for (i = 1; i < 4; i++) {
                    plane_draw_scrolling_frame(&G_h01_5C32);
                    switch_display_buffer();
                }
                return p;
            } else {
                play_sound(0x2b);
                return p;
            }
        } else {
            G_h01_0A89++;
            plane_screen_y = (float)(t - 4);
            if (plane_heading > 11) {
                plane_heading = 1;
                if (plane_speed < 4)
                    plane_speed = 4.0;
            } else if (plane_heading > 7) {
                plane_heading = 7;
                if (plane_speed < 4)
                    plane_speed = 4.0;
            } else {
                plane_heading = 5;
                plane_speed = 5.0;
            }
            play_sound(0x42);
        }
    }

    p = &G_h01_544E;
    p->b52 = G_h01_5E41;
    p->w0 = (int)plane_screen_x;
    p->w2 = (int)plane_screen_y;
    G_h01_2F10 = (int)((float)plane_heading_top_collision_offsets[plane_heading] + plane_screen_y);
    G_h01_2F12 = (int)((float)plane_heading_bottom_collision_offsets[plane_heading] + plane_screen_y);
    G_h01_2F14 = (int)((float)plane_heading_left_collision_offsets[plane_heading] + plane_screen_x);
    G_h01_2F16 = (int)((float)plane_heading_right_collision_offsets[plane_heading] + plane_screen_x);
    G_h01_5E3E = 0;
    G_h01_5E3C = 0;
    return p;
}
