/* Direct reconstruction candidate for ov11_F_0558. */
extern int jg_camera_is_scrolling;
extern int G_h01_8A44;
extern int G_h01_8A48;
extern int jg_camera_x;
extern int jg_camera_target_x;
extern int jg_player_x;
extern int jg_player_state;
extern int jg_camera_stops[16];

recovered()
{
    if (jg_camera_is_scrolling) {
        if (G_h01_8A48 == 1) {
            jg_camera_x += 8;
            if (jg_camera_x >= jg_camera_target_x) {
                jg_camera_x = jg_camera_target_x;
                jg_camera_is_scrolling = 0;
                G_h01_8A44 = 1;
            }
        } else {
            jg_camera_x -= 8;
            if (jg_camera_x <= jg_camera_target_x) {
                jg_camera_x = jg_camera_target_x;
                jg_camera_is_scrolling = 0;
                G_h01_8A44 = 1;
            }
        }
    } else if (jg_player_x >= jg_camera_x + 240 && jg_camera_x < 856) {
        jg_camera_is_scrolling = 1;
        jg_camera_target_x = jg_camera_stops[jg_player_x / 104 - 1];
        G_h01_8A48 = 1;
    } else if (jg_player_x < jg_camera_x + 72 && jg_player_state != 8 && jg_player_state != 6 && jg_camera_x > 0) {
        jg_camera_is_scrolling = 1;
        jg_camera_target_x = jg_camera_stops[jg_player_x / 104 - 1];
        G_h01_8A48 = 0;
    }
}
