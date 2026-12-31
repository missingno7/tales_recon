/* Direct reconstruction candidate for ov11_F_23F4. */
extern int jg_bird_state;
extern int jg_bird_animation;
extern int jg_bird_animation_y;
extern int jg_bird_x;
extern int jg_bird_y;
extern int jg_bird_previous_x;
extern int jg_bird_previous_y;
extern int jg_bird_erase_x;
extern int jg_bird_erase_y;
extern int jg_advance_scheduled_sprite_motion();

recovered()
{
    if (jg_bird_state) {
        jg_bird_animation = jg_bird_x;
        jg_bird_animation_y = jg_bird_y;
        jg_advance_scheduled_sprite_motion(&jg_bird_animation);
    }
    jg_bird_erase_x = jg_bird_previous_x;
    jg_bird_erase_y = jg_bird_previous_y;
    jg_bird_previous_x = jg_bird_x;
    jg_bird_previous_y = jg_bird_y;
}