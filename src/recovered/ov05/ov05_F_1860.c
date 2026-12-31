/* ov05_F_1860: per-frame float state machine over plane_screen_x/5E38 and the 0A7E gain; returns one of two record pointers. */
struct Blob {
    int w0;
    int w2;
    char f4[48];
    char b52;
};
extern struct Blob flight_crashed_plane_sprite;
extern struct Blob flight_player_plane_sprite;
extern float plane_heading_vectors[32];
extern float plane_side_slip_vectors[32];
extern char plane_heading_left_collision_offsets[16];
extern char plane_heading_top_collision_offsets[16];
extern char plane_heading_right_collision_offsets[16];
extern char plane_heading_bottom_collision_offsets[16];
extern float plane_speed;
extern char plane_ground_bounces;
extern int plane_first_visible_segment;
extern int plane_current_segment;
extern int plane_collision_top;
extern int plane_collision_bottom;
extern int plane_collision_left;
extern int plane_collision_right;
extern int flight_water_splash_sprite;
extern int flight_water_splash_sprite_y;
extern int flight_water_splash_sprite_frame_rows;
extern float plane_screen_x;
extern float plane_screen_y;
extern int plane_steer_down_pressed;
extern int plane_steer_up_pressed;
extern int plane_heading;
extern char plane_heading_low_byte;
extern int plane_course_segments;
extern int plane_scroll_offset;
extern int plane_course_segment_types[1][2];
extern int switch_display_buffer();
extern int play_sound();
extern int plane_draw_scrolling_frame();
extern int plane_heading_nose_down();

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
        plane_screen_x += plane_side_slip_vectors[plane_heading * 2];
        plane_screen_y -= plane_side_slip_vectors[plane_heading * 2 + 1];
        if (plane_heading == 12)
            plane_speed = plane_speed + 0.6;
        else
            plane_speed = plane_speed + 0.4;
    }
    if (plane_heading > 0 && plane_heading < 8) {
        plane_screen_x -= plane_side_slip_vectors[plane_heading * 2];
        plane_screen_y += plane_side_slip_vectors[plane_heading * 2 + 1];
        if (plane_heading == 4)
            plane_speed = plane_speed + -0.4;
        else
            plane_speed = plane_speed + -0.17;
    }
    if (plane_heading >= 4 && plane_heading <= 12) {
        if (plane_steer_down_pressed > 0 && plane_speed > 0) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (plane_steer_up_pressed > 0 && plane_speed > 2) {
            plane_heading--;
            if (plane_heading < 0)
                plane_heading += 16;
        }
    } else {
        if (plane_steer_down_pressed > 0 && plane_speed > 2) {
            plane_heading++;
            if (plane_heading > 15)
                plane_heading = 0;
        } else if (plane_steer_up_pressed > 0 && plane_speed > 0) {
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
        plane_heading = plane_heading_nose_down(plane_heading);
    if (plane_screen_y < 0.0) {
        plane_heading = plane_heading_nose_down(plane_heading);
        plane_screen_y = 0.0;
    } else if (plane_screen_y > (float)t) {
        if (plane_current_segment >= plane_course_segments - 1 && (plane_heading > 12 || plane_heading == 0)) {
            plane_heading = 0;
            plane_screen_y = (float)t;
        } else if (plane_ground_bounces > 1) {
            plane_speed = 0.0;
            plane_heading = 0;
            plane_screen_y = (float)t;
            p = &flight_crashed_plane_sprite;
            p->b52 = 0;
            p->w0 = (int)(plane_screen_x + 8);
            p->w2 = (int)(plane_screen_y + -14);
            if (plane_course_segment_types[plane_current_segment][0] == 12) {
                play_sound(0x3a);
                flight_water_splash_sprite = (int)(plane_screen_x + -24);
                flight_water_splash_sprite_y = 0xb0 - flight_water_splash_sprite_frame_rows - 8;
                for (i = 1; i < 4; i++) {
                    plane_draw_scrolling_frame(&flight_water_splash_sprite);
                    switch_display_buffer();
                }
                return p;
            } else {
                play_sound(0x2b);
                return p;
            }
        } else {
            plane_ground_bounces++;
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

    p = &flight_player_plane_sprite;
    p->b52 = plane_heading_low_byte;
    p->w0 = (int)plane_screen_x;
    p->w2 = (int)plane_screen_y;
    plane_collision_top = (int)((float)plane_heading_top_collision_offsets[plane_heading] + plane_screen_y);
    plane_collision_bottom = (int)((float)plane_heading_bottom_collision_offsets[plane_heading] + plane_screen_y);
    plane_collision_left = (int)((float)plane_heading_left_collision_offsets[plane_heading] + plane_screen_x);
    plane_collision_right = (int)((float)plane_heading_right_collision_offsets[plane_heading] + plane_screen_x);
    plane_steer_up_pressed = 0;
    plane_steer_down_pressed = 0;
    return p;
}
