extern int opening_glomgold_lines[1]; extern int G_h01_039A[1]; extern long G_h01_039C[1];
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int opening_large_balloon_sprite;
extern int opening_large_balloon_sprite_y;
extern int opening_glomgold_talking_head_sprite;
extern int opening_glomgold_talking_head_sprite_y;
extern int opening_glomgold_arm_sprite;
extern int opening_glomgold_arm_sprite_y;
extern char office_scrooge_head_sprite_frame;
extern int office_scrooge_head_sprite;
extern int opening_glomgold_body_sprite;
extern int opening_glomgold_head_sprite;
extern int opening_glomgold_hand_sprite;
extern char input_fire_action_pending;

extern int Delay();
extern int BltBitMap();
extern int draw_masked_sprite();
extern int next_random_number();
extern int switch_display_buffer();
extern int poll_controller_and_keyboard_input();
extern int play_sound();
extern int draw_text();

recovered(first, last, limit)
int first;
int last;
int limit;
{
	int row;
	int pass;

	opening_large_balloon_sprite = 0;
	opening_large_balloon_sprite_y = 0;
	opening_glomgold_talking_head_sprite = 0x97;
	opening_glomgold_talking_head_sprite_y = 0x22;
	opening_glomgold_arm_sprite = 0xc1;
	opening_glomgold_arm_sprite_y = 0x52;
	office_scrooge_head_sprite_frame = 2;

	for (pass = 0; pass < limit; ++pass) {
		BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap,
			0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
		draw_masked_sprite(&office_scrooge_head_sprite);
		draw_masked_sprite(&opening_large_balloon_sprite);
		draw_masked_sprite(&opening_glomgold_body_sprite);
		if ((unsigned int)(next_random_number() & 0x100) < 0x80)
			draw_masked_sprite(&opening_glomgold_arm_sprite);
		else
			draw_masked_sprite(&opening_glomgold_hand_sprite);
		draw_masked_sprite(&opening_glomgold_talking_head_sprite);

		for (row = first - 1; row < last; ++row)
			draw_text(*((int *)((char *)opening_glomgold_lines + ((long)row << 3))),
				*((int *)((char *)G_h01_039A + ((long)row << 3))),
				*((long *)((char *)G_h01_039C + ((long)row << 3))), 0, 1);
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
			0L, 0L, 0x140L, 0xc8L, 0xc0L, 0xffL, 0L);
		draw_masked_sprite(&office_scrooge_head_sprite);
		draw_masked_sprite(&opening_large_balloon_sprite);
		draw_masked_sprite(&opening_glomgold_body_sprite);
		if ((unsigned int)(next_random_number() & 0x100) < 0x80)
			draw_masked_sprite(&opening_glomgold_arm_sprite);
		else
			draw_masked_sprite(&opening_glomgold_hand_sprite);
		draw_masked_sprite(&opening_glomgold_head_sprite);

		for (row = first - 1; row < last; ++row)
			draw_text(*((int *)((char *)opening_glomgold_lines + ((long)row << 3))),
				*((int *)((char *)G_h01_039A + ((long)row << 3))),
				*((long *)((char *)G_h01_039C + ((long)row << 3))), 0, 1);
    switch_display_buffer();
		poll_controller_and_keyboard_input();
		if (input_fire_action_pending) {
			play_sound(0);
			return;
		}

		Delay((unsigned long)((((unsigned)next_random_number() & 2) + 1) * 5));
		poll_controller_and_keyboard_input();
		if (input_fire_action_pending) {
			play_sound(0);
			return;
		}
	}
	Delay(15L);
}