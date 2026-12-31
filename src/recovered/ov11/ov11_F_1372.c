/* Direct reconstruction candidate for ov11_F_1372. */
struct Target { int x; int y; };
extern int jg_player_erase_x;
extern int jg_player_erase_y;
extern int jg_player_previous_x;
extern int jg_player_previous_y;
extern long jg_player_previous_sprite;
extern long jg_player_erase_sprite;
extern int jg_player_faces_right;
extern int jg_player_x;
extern int jg_player_y;
extern struct Target *jg_player_sprite;
extern int jg_player_state;
extern int jg_camera_x;
extern int draw_masked_sprite();

recovered()
{
    long unused;

    jg_player_erase_x = jg_player_previous_x;
    jg_player_erase_y = jg_player_previous_y;
    jg_player_erase_sprite = jg_player_previous_sprite;
    jg_player_previous_x = jg_player_x - (jg_player_faces_right ? 16 : 0);
    jg_player_previous_y = jg_player_y;
    jg_player_previous_sprite = jg_player_sprite;
    jg_player_sprite->x = jg_player_previous_x - jg_camera_x;
    jg_player_sprite->y = jg_player_y + 1;
    if (jg_player_state != 45)
        draw_masked_sprite(jg_player_sprite);
}
