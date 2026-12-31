struct Record { int field0; char unused0[22]; int field24; int field26; int field28; int field30; int field32; int field34; char unused1[28]; };
struct Row { int field0; int field2; int field4; };
extern struct Record jg_actor_records[1];
extern int jg_camera_stops[16];
extern struct Row G_h01_12C0[32];
extern int grid_shown_player_frame[16];
extern int G_h01_7A92;
extern int jg_full_redraw_countdown;
extern int jg_player_faces_right;
extern int jg_player_x;
extern int jg_player_y;
extern int G_h01_A14E;
extern unsigned int next_random_number();
extern int play_sound();
extern int integer_within_inclusive_range();
extern int jg_set_actor_state();
extern int jg_start_animation_sequence();
extern int jg_advance_animation_sequence();
extern int jg_animation_is_at_last_step();

recovered(index)
int index;
{
    int *object;
    int changed;
    int redraw;
    int near;
    object = (int *)&jg_actor_records[index];
    changed = 0;
    redraw = 0;
    near = jg_animation_is_at_last_step(object + 1);
    object[31]--;
    changed = 1;
    switch (object[22]) {
    case 14:
        if (object[31] == 0) {
            if (object[15] > jg_player_x && object[0] != 0 &&
                (int)next_random_number() % 100 < 75) {
                object[22] = 12; changed = 1; redraw = 1;
            } else if (object[15] > ((8 >> jg_player_faces_right) + jg_player_x - 32) &&
                       (int)next_random_number() % 100 < 75) {
                object[22] = 16; object[16] = 8;
                grid_shown_player_frame[9] = (jg_player_x - object[15] + 12) % 64;
                object[15] = object[17] + grid_shown_player_frame[9];
                changed = 1; redraw = 1;
            }
        }
        break;
    case 16:
        if (object[15] < ((8 >> jg_player_faces_right) + jg_player_x - 64)) {
            object[22] = 14; object[15] = object[17];
            changed = 1; redraw = 1;
        } else if (object[23] == 0 &&
                   (int)next_random_number() % 100 < jg_camera_stops[15]) {
            object[22] = 17; G_h01_7A92 = index;
            object[23] = 1; object[24] = 3;
            object[25] = object[28] = object[27] = object[15] + 8;
            object[26] = object[30] = object[29] = object[16] + 28;
            changed = 1; redraw = 1;
        }
        break;
    case 17:
        if (object[31] == 0)
            goto state17_body;
        goto state17_done;
state17_body:
        if (near) {
            object[22] = 14; changed = 1; redraw = 1;
        } else {
            if (object[4] == 2) play_sound(96);
            jg_advance_animation_sequence(2, object + 1);
        }
state17_done:
        break;
    case 12:
        if (object[31] == 0)
            goto state12_body;
        goto state12_done;
state12_body:
        if (near) {
                object[16] += 12;
                if (object[16] > 80) {
                    object[22] = 13;
                    changed = 1;
                    redraw = 1;
                } else if (object[16] + 28 < jg_player_y + 32) {
                    changed = 1;
                    redraw = 1;
                } else {
                    object[22] = 13;
                    changed = 1;
                    redraw = 1;
                }
            } else {
                jg_advance_animation_sequence(2, object + 1);
            }
state12_done:
        break;

    case 11:
        if (object[31] == 0)
            goto state11_body;
        goto state11_done;
state11_body:
        if (near) {
                object[16] -= 12;
                if (object[16] < 16) {
                    object[22] = 14;
                    changed = 1;
                    redraw = 1;
                } else if (object[16] + 32 > jg_player_y + 32 || object[15] < jg_player_x) {
                    changed = 1;
                    redraw = 1;
                } else {
                    object[22] = 13;
                    changed = 1;
                    redraw = 1;
                }
            } else {
                jg_advance_animation_sequence(2, object + 1);
            }
state11_done:
        break;

    case 13:
        if (object[31] <= 0) {
            if ((int)next_random_number() % 100 < jg_camera_stops[13]) {
                if (object[23] == 0 &&
                    ((8 >> jg_player_faces_right) + jg_player_x) <= object[15]) {
                    object[22] = 15; G_h01_12C0[16].field0 = 1;
                    changed = 1; redraw = 1; G_h01_7A92 = index;
                    G_h01_A14E = 0; object[23] = 1; object[24] = 0;
                    object[25] = object[28] = object[27] = object[15] + 44;
                    object[26] = object[30] = object[29] = object[16] + 22;
                }
            } else if ((int)next_random_number() % 100 < jg_camera_stops[14]) {
                if (integer_within_inclusive_range(object[15] - 32,
                               (8 >> jg_player_faces_right) + jg_player_x,
                               object[15] + 32) != 0 || object[15] < jg_player_x) {
                    object[22] = 11; changed = 1; redraw = 1;
                } else if (object[16] + 20 < jg_player_y && object[16] < 80) {
                    object[22] = 12; changed = 1; redraw = 1;
                } else if (object[16] + 20 > jg_player_y + 32) {
                    object[22] = 11; changed = 1; redraw = 1;
                }
            }
        }
        break;
    case 15:
        if (near) {
            object[22] = 13; changed = 1; redraw = 1;
        } else {
            if (object[4] == 1 && G_h01_12C0[16].field0 != 0) {
                play_sound(96); G_h01_12C0[16].field0 = 0;
                jg_advance_animation_sequence(2, object + 1);
            } else {
                jg_advance_animation_sequence(2, object + 1);
            }
        }
        break;
    case 18:
        if (near) { object[22] = 13; changed = 1; redraw = 1; }
        else jg_advance_animation_sequence(2, object + 1);
        break;
    }
    if (jg_full_redraw_countdown != 0 || changed) jg_set_actor_state(index, 7);
    if (redraw) jg_start_animation_sequence(2, object + 1, object[22], object[15], object[16]);
    if (object[31] <= 0) object[31] = grid_shown_player_frame[8];
}
