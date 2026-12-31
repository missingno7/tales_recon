extern int jg_player_erase_x;
extern int jg_player_erase_y;
struct Object;
extern struct Object *jg_player_erase_sprite;
extern struct Object *jg_nephew_narrow_sprite;
extern struct Object *jg_nephew_wide_sprite;
extern struct Object *jg_nephew_action_sprite;
extern struct Object *jg_splash_sprite;
extern int jg_queue_background_restore_rectangle();
extern int jg_set_grid_states_in_rectangle();

recovered()
{
    if (jg_player_erase_sprite == jg_nephew_narrow_sprite ||
        jg_player_erase_sprite == jg_nephew_action_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 0x28, 0x21, 0x16);
        jg_set_grid_states_in_rectangle(jg_player_erase_x, jg_player_erase_y, 0x28, 0x21, 0x0a);
    } else if (jg_player_erase_sprite == jg_nephew_wide_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 0x30, 0x29, 0x16);
        jg_set_grid_states_in_rectangle(jg_player_erase_x, jg_player_erase_y, 0x30, 0x29, 0x0a);
    } else if (jg_player_erase_sprite == jg_splash_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 0x58, 0x22, 0x16);
        jg_set_grid_states_in_rectangle(jg_player_erase_x, jg_player_erase_y, 0x58, 0x22, 0x0a);
    }
}
