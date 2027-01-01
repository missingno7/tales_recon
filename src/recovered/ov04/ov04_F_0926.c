/* Direct recovery candidate for ov04_F_0926. */
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int opening_scrooge_lines;
extern int G_h01_0322;
extern long G_h01_0324;
extern int office_scrooge_head_sprite;
extern int opening_glomgold_body_sprite;
extern int opening_glomgold_head_sprite;
extern int opening_glomgold_hand_sprite;
extern int opening_small_balloon_sprite;
extern int opening_small_balloon_sprite_y;
extern char office_scrooge_head_sprite_frame;
extern char input_fire_action_pending;
extern int BltBitMap();
extern int draw_masked_sprite();
extern int draw_text();
extern int switch_display_buffer();
extern int poll_controller_and_keyboard_input();
extern int play_sound();
extern int Delay();
extern unsigned int next_random_number();

recovered(first,last,rounds)
int first,last,rounds;
{
    int i;
    int round;

    opening_small_balloon_sprite = 128;
    opening_small_balloon_sprite_y = 0;
    for (round = 0; round < rounds; ++round) {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
            0L, 0L, 320L, 200L, 192L, 255L, 0L);
        office_scrooge_head_sprite_frame = 3;
        draw_masked_sprite(&office_scrooge_head_sprite);
        draw_masked_sprite(&opening_glomgold_body_sprite);
        draw_masked_sprite(&opening_glomgold_head_sprite);
        draw_masked_sprite(&opening_glomgold_hand_sprite);
        draw_masked_sprite(&opening_small_balloon_sprite);
        for (i = first - 1; i < last; ++i)
            draw_text(*((int *)((char *)&opening_scrooge_lines + ((long)i << 3))),
                *((int *)((char *)&G_h01_0322 + ((long)i << 3))),
                *((long *)((char *)&G_h01_0324 + ((long)i << 3))), 0, 1);
        switch_display_buffer();
        poll_controller_and_keyboard_input();
        if (input_fire_action_pending) {
            play_sound(0);
            return;
        }
        Delay(5L);
        poll_controller_and_keyboard_input();
        if (input_fire_action_pending) {
            play_sound(0);
            return;
        }
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
            0L, 0L, 320L, 200L, 192L, 255L, 0L);
        office_scrooge_head_sprite_frame = 2;
        draw_masked_sprite(&office_scrooge_head_sprite);
        draw_masked_sprite(&opening_glomgold_body_sprite);
        draw_masked_sprite(&opening_glomgold_head_sprite);
        draw_masked_sprite(&opening_glomgold_hand_sprite);
        draw_masked_sprite(&opening_small_balloon_sprite);
        for (i = first - 1; i < last; ++i)
            draw_text(*((int *)((char *)&opening_scrooge_lines + ((long)i << 3))),
                *((int *)((char *)&G_h01_0322 + ((long)i << 3))),
                *((long *)((char *)&G_h01_0324 + ((long)i << 3))), 0, 1);
        switch_display_buffer();
        poll_controller_and_keyboard_input();
        if (input_fire_action_pending) {
            play_sound(0);
            return;
        }
        Delay((long)(unsigned)(((next_random_number() & 2) + 1) * 5));
        poll_controller_and_keyboard_input();
        if (input_fire_action_pending) {
            play_sound(0);
            return;
        }
    }
    Delay(15L);
}
