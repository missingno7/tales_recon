struct Lookup { int index; int f2; };
struct Obj14 {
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
};
extern struct Lookup plane_course_segment_objects[16];
extern struct Obj14 plane_object_records[16];
extern char plane_races_rival;
extern int plane_rival_segment;
extern int plane_course_segments;
extern int flight_rival_plane_sprite;
extern int plane_reward_contact_pending;
extern int plane_reward_already_collected;
extern int plane_current_segment;
extern int plane_contact_suppression_segment;
extern int plane_contact_suppression_kind;
extern int G_h01_0A90;
extern float plane_speed;
extern char plane_collision_recovery_pending;
extern char plane_caught_in_power_line;
extern char plane_whale_spout_hit;
extern int plane_collision_top;
extern int plane_collision_bottom;
extern int plane_collision_left;
extern int plane_collision_right;
extern long total_money;
extern float plane_screen_x;
extern float plane_screen_y;
extern int plane_steer_down_pressed;
extern int plane_steer_up_pressed;
extern int plane_heading;
extern int plane_power_line_1_x;
extern int plane_power_line_1_y;
extern int plane_power_line_2_x;
extern int plane_power_line_2_y;
extern char plane_reward_text_step;
extern int play_sound();
extern unsigned int next_random_number();
extern int clear_input_direction_and_fire_state();
extern int plane_play_heading_spin_effect();

recovered()
{
    int x0;
    int y0;
    int k;
    int unk8;
    struct Obj14 *p;
    int x_a;
    int x_b;
    int y_a;
    int y_b;

    if (plane_races_rival && plane_rival_segment >= plane_course_segments && flight_rival_plane_sprite > 288)
        return 2;
    if (plane_contact_suppression_segment != plane_current_segment)
        plane_contact_suppression_segment = 0;
    x0 = (int)(plane_screen_x + 16);
    y0 = (int)(plane_screen_y + 16);
    k = plane_current_segment;
    if (plane_course_segment_objects[k].index == -1)
        return 0;
    p = (struct Obj14 *)&plane_object_records[plane_course_segment_objects[k].index];
    while (p->id == k) {
        if (plane_reward_contact_pending != 0) {
            if (plane_heading < 4 || plane_heading > 12)
                plane_heading = 0;
            else
                plane_heading = 8;
            if (plane_reward_already_collected == 0) {
                plane_reward_contact_pending = 0;
                play_sound(57);
                plane_reward_text_step = 1;
                total_money += 50;
                plane_reward_already_collected = 1;
            }
            return 0;
        }
        if (((p->b12 == 0x2a || p->b12 == 0x2b) && p->b13 == 0)
            || ((p - 2)->b12 == 0x11 && ((p - 2)->b13 < 1 || (p - 2)->b13 > 3))
            || p->b12 == 0x1a || p->b12 == 0x3a) {
            p++;
            continue;
        }
        if ((p->b12 == 0x2c && (p - 1)->b13 != 4) || (p->b12 == 0x2d && (p - 2)->b13 != 5)) {
            p++;
            continue;
        }
        if (p->b12 == 0x1f && p->b13 == 0) {
            p++;
            continue;
        }
        y_a = p->w4;
        y_b = p->w4 + p->w10;
        x_a = p->w2;
        x_b = p->w2 + p->w8;
        switch (p->b12) {
        case 0x11:
            y_a += 10;
            x_a += 4;
            break;
        case 0x28:
        case 0x29:
            y_b -= 5;
            y_a += 9;
            x_a += 20;
            x_b -= 20;
            break;
        case 0x21:
        case 0x22:
            y_a += 9;
            x_a += 20;
            x_b -= 20;
            y_b += 3;
            break;
        case 0x23:
        case 0x24:
            if (plane_speed > 7) {
                x_a = x_a + p->b6 + 24;
                x_b = x_b + p->b6 - 24;
            } else {
                x_a = x_a + p->b6 + 30;
                x_b = x_b + p->b6 - 30;
            }
            break;
        case 0x1c:
            if (plane_speed > 7) {
                x_a += 25;
                x_b -= 25;
            } else {
                x_a += 37;
                x_b -= 37;
            }
            break;
        case 0x20:
            x_a -= 4;
            x_b += 4;
            break;
        case 0x1f:
            x_a += 6;
            x_b -= 6;
            y_b -= 10;
            break;
        case 0x1b:
            x_a += 8;
            y_a += 10;
            break;
        case 0x34:
            x_a += 32;
            y_a += 6;
            break;
        case 0x31:
            y_a += 16;
            y_b = y_a + 20;
            x_b = x_a + 80;
            x_a += 6;
            break;
        default:
            break;
        }
        if ((p - 2)->b12 == 0x11 && p->b13 != 0x14) {
            x_a -= 8;
            x_b += 8;
            y_a -= 8;
            y_b += 8;
        }
        if (plane_collision_bottom > y_a && plane_collision_top < y_b && plane_collision_right > x_a && plane_collision_left < x_b) {
            if (plane_contact_suppression_segment == plane_current_segment && p->b12 == plane_contact_suppression_kind)
                return 0;
        switch (p->b12) {
        case 0x2a:
        case 0x2b:
            plane_screen_y = 136.0;
            plane_heading = (next_random_number() & 1) ? 8 : 0;
            G_h01_0A90 = 1;
            plane_contact_suppression_segment = k;
            plane_contact_suppression_kind = p->b12;
            clear_input_direction_and_fire_state();
            plane_steer_up_pressed = 0;
            plane_steer_down_pressed = 0;
            return 0;
        case 0x2c:
            plane_whale_spout_hit = 1;
            break;
        case 0x34:
            plane_power_line_1_x = p->w2 + 0x40;
            plane_power_line_1_y = p->w4 + 8;
            plane_power_line_2_x = p->w2 + 0x30;
            plane_power_line_2_y = p->w4 + 0x23;
            G_h01_0A90 = 1;
            plane_caught_in_power_line = 1;
            return 0;
        case 0x2d:
            plane_whale_spout_hit = 2;
            break;
        case 0x1f:
            plane_collision_recovery_pending = 1;
            break;
        case 0x1b:
            plane_screen_x = 288.0;
            return 1;
        case 0x21:
        case 0x22:
        case 0x28:
        case 0x29:
            plane_play_heading_spin_effect();
            if (plane_heading > 8 && plane_heading < 16)
                plane_speed = 1.0;
            G_h01_0A90 = 1;
            plane_contact_suppression_segment = k;
            plane_contact_suppression_kind = p->b12;
            return 0;
        case 0x1c:
            plane_heading = (plane_heading + 8) & 15;
            play_sound(53);
            return 0;
        case 0x23:
        case 0x24:
            plane_heading = (plane_heading + 8) & 15;
            play_sound(50);
            return 0;
        case 0x31:
            if (plane_collision_left > x_a && plane_collision_right < x_b) {
                if (plane_collision_top < y_a) {
                    if (plane_heading > 8)
                        plane_heading = 16 - plane_heading;
                    else if (plane_heading == 0)
                        plane_heading = 2;
                    else if (plane_heading == 8)
                        plane_heading = 6;
                } else {
                    if (plane_heading < 4 || plane_heading > 12)
                        plane_heading = 0;
                    else
                        plane_heading = 8;
                }
            } else {
                plane_heading = (plane_heading + 8) & 15;
            }
            G_h01_0A90 = 1;
            play_sound(50);
            return 0;
        default:
            play_sound(66);
            break;
        }
        plane_heading = next_random_number() & 15;
        plane_contact_suppression_segment = k;
        plane_contact_suppression_kind = p->b12;
        G_h01_0A90 = 1;
        if (plane_heading > 8 && plane_heading < 16)
            plane_speed = 1.0;
        if (plane_screen_y >= 144)
            plane_heading = 0;
        }
        p++;
    }
    return 0;
}
