/* Wealth comparison overlay (ov06), in original address order: the scales at the end of a contest.
 * The rival's gold hangs on the left, the player's on the right. Readability grouping only; no
 * claim of historical source filenames or original object/TU boundaries.
 */

#include "game.h"

#define DOLLARS_A_PILE 10000L
#define NO_GOLD -1

/* The five beams, from the right end down to the left end down. */
#define RIGHT_DOWN 0
#define LEANING_RIGHT 1
#define LEVEL 2
#define LEANING_LEFT 3
#define LEFT_DOWN 4

extern struct Sprite wealth_beam_right_down_sprite;
extern struct Sprite wealth_beam_leaning_right_sprite;
extern struct Sprite wealth_beam_level_sprite;
extern struct Sprite wealth_beam_left_down_sprite;
extern struct Sprite wealth_beam_leaning_left_sprite;
extern struct Sprite wealth_scale_pan_sprite;
extern struct Sprite wealth_glomgold_portrait_sprite;
extern struct Sprite wealth_scrooge_portrait_sprite;
extern struct Sprite wealth_gold_pile_1_sprite[5];
extern struct Sprite wealth_sparkle_sprite;
extern int wealth_level_left_x;
extern int wealth_level_left_y;
extern int wealth_level_right_x;
extern int wealth_level_right_y;
extern int wealth_steep_left_x;
extern int wealth_steep_high_y;
extern int wealth_steep_right_x;
extern int wealth_steep_low_y;
extern int wealth_leaning_left_x;
extern int wealth_leaning_high_y;
extern int wealth_leaning_right_x;
extern int wealth_leaning_low_y;
extern int wealth_rival_top_pile_x;
extern int wealth_rival_top_pile_y;
extern int wealth_player_top_pile_x;
extern int wealth_player_top_pile_y;

/* Loads the scene, shows it and waits up to 200 frames for the player. */
endgame_show_wealth_comparison()
{
    int unused;
    long main_archive;
    int unused2;

    play_sound(SCENE_CHANGE_SOUND);
    WAIT_FOR_SOUND();
    free_scene_sample_set();
    fade_palette_to_black();
    SetRast(screen_rast_port, 0L);
    main_archive = arc_file;
    request_disk(2);
    arc_file = Open("DT2:mac.arc", 1005L);
    arc_read_index(arc_file);
    LoadIT(0, &wealth_beam_right_down_sprite);
    LoadIT(1, &wealth_beam_leaning_right_sprite);
    LoadIT(2, &wealth_beam_level_sprite);
    LoadIT(3, &wealth_beam_left_down_sprite);
    LoadIT(4, &wealth_beam_leaning_left_sprite);
    LoadIT(5, archive_image_bitmap);
    LoadIT(6, &wealth_scale_pan_sprite);
    LoadIT(7, &wealth_glomgold_portrait_sprite);
    LoadIT(8, &wealth_scrooge_portrait_sprite);
    LoadIT(9, &wealth_gold_pile_1_sprite[0]);
    LoadIT(10, &wealth_gold_pile_1_sprite[1]);
    LoadIT(11, &wealth_gold_pile_1_sprite[2]);
    LoadIT(12, &wealth_gold_pile_1_sprite[3]);
    LoadIT(13, &wealth_gold_pile_1_sprite[4]);
    LoadIT(14, &wealth_sparkle_sprite);
    play_sound(NO_SOUND);
    clear_input_direction_and_fire_state();
    wealth_beam_right_down_sprite.x = 40;
    wealth_beam_right_down_sprite.y = 79;
    wealth_beam_leaning_right_sprite.x = 40;
    wealth_beam_leaning_right_sprite.y = 98;
    wealth_beam_level_sprite.x = 40;
    wealth_beam_level_sprite.y = 116;
    wealth_beam_left_down_sprite.x = 48;
    wealth_beam_left_down_sprite.y = 79;
    wealth_beam_leaning_left_sprite.x = 40;
    wealth_beam_leaning_left_sprite.y = 98;
    wealth_level_left_x = 0;
    wealth_level_left_y = 79;
    wealth_level_right_x = 212;
    wealth_level_right_y = 79;
    wealth_steep_left_x = 8;
    wealth_steep_high_y = 44;
    wealth_steep_right_x = 208;
    wealth_steep_low_y = 116;
    wealth_leaning_left_x = 0;
    wealth_leaning_high_y = 62;
    wealth_leaning_right_x = 208;
    wealth_leaning_low_y = 97;
    wealth_glomgold_portrait_sprite.x = 2;
    wealth_glomgold_portrait_sprite.y = 200 - wealth_glomgold_portrait_sprite.frame_rows + 1;
    wealth_scrooge_portrait_sprite.x = 238;
    wealth_scrooge_portrait_sprite.y = 200 - wealth_scrooge_portrait_sprite.frame_rows + 3;
    endgame_present_wealth_result();
    clear_input_direction_and_fire_state();
    wait_for_fire_input(40);
    FREE_SPRITE(wealth_gold_pile_1_sprite[0]);
    FREE_SPRITE(wealth_gold_pile_1_sprite[1]);
    FREE_SPRITE(wealth_gold_pile_1_sprite[2]);
    FREE_SPRITE(wealth_gold_pile_1_sprite[3]);
    FREE_SPRITE(wealth_gold_pile_1_sprite[4]);
    FREE_SPRITE(wealth_sparkle_sprite);
    Close(arc_file);
    request_disk(1);
    arc_file = main_archive;
    arc_read_index(arc_file);
}

/* Writes both totals from the last digit on, a digit each ten frames. */
endgame_animate_wealth_totals(rival_x, player_x, rival_total, player_total, pen, background)
int rival_x;
int player_x;
long rival_total;
long player_total;
char pen;
char background;
{
    char rival_digits[11];
    char player_digits[11];
    int rival_first;
    int player_first;
    int rival_right;
    int player_right;

    rival_right = rival_x;
    player_right = player_x;
    rival_digits[10] = 0;
    player_digits[10] = 0;
    rival_first = 10;
    player_first = 10;

    do {
        if (rival_total > 0L || rival_first == 10) {
            rival_digits[--rival_first] = (rival_total % 10L) + '0';
            rival_x = rival_right - ((10 - rival_first) << 3);
        }
        if (player_total > 0L || player_first == 10) {
            player_digits[--player_first] = (player_total % 10L) + '0';
            player_x = player_right - ((10 - player_first) << 3);
        }
        draw_text(rival_x, 191, &rival_digits[rival_first], pen, background);
        draw_text(player_x, 179, &player_digits[player_first], pen, background);
        switch_display_buffer();
        Delay(10L);
        rival_total = rival_total / 10L;
        player_total = player_total / 10L;
    } while (rival_total > 0L || player_total > 0L);

    draw_text(rival_x, 191, &rival_digits[rival_first], pen, background);
    draw_text(player_x, 179, &player_digits[player_first], pen, background);
    switch_display_buffer();
}

/* Draws the beam and both pans with the gold on them, piles 0 to last_pile. */
endgame_draw_positioned_sprite_group(left_x, left_y, right_x, right_y, beam, portrait_frame, rival_last_pile, player_last_pile)
int left_x, left_y, right_x, right_y;
long beam;
char portrait_frame;
int rival_last_pile, player_last_pile;
{
    int i;
    int unused;
    struct Sprite *rival_pile;
    struct Sprite *player_pile;
    int to_pixels;

    to_pixels = 3;
    rival_pile = wealth_gold_pile_1_sprite;
    player_pile = wealth_gold_pile_1_sprite;
    draw_masked_sprite(beam);
    wealth_scale_pan_sprite.x = left_x;
    wealth_scale_pan_sprite.y = left_y;
    for (i = 0; i <= rival_last_pile; i++) {
        rival_pile->x = ((112 - (rival_pile->frame_bytes_per_row << to_pixels)) >> 1) + wealth_scale_pan_sprite.x;
        rival_pile->y = wealth_scale_pan_sprite.y - rival_pile->frame_rows;
        if (i == 0)
            rival_pile->x = rival_pile->x + 8;
        else if (i == 1)
            rival_pile->y = rival_pile->y - 14;
        else if (i == 3) {
            rival_pile->x = rival_pile->x - 8;
            rival_pile->y = rival_pile->y - 13;
        } else if (i == 4)
            rival_pile->y = rival_pile->y - 27;
        draw_masked_sprite(rival_pile);
        wealth_rival_top_pile_x = rival_pile->x;
        wealth_rival_top_pile_y = rival_pile->y;
        rival_pile++;
    }
    if (rival_last_pile > NO_GOLD)
        rival_pile--;
    draw_masked_sprite(&wealth_scale_pan_sprite);
    wealth_scale_pan_sprite.x = right_x;
    wealth_scale_pan_sprite.y = right_y;
    for (i = 0; i <= player_last_pile; i++) {
        player_pile->x = ((112 - (player_pile->frame_bytes_per_row << to_pixels)) >> 1) + wealth_scale_pan_sprite.x;
        player_pile->y = wealth_scale_pan_sprite.y - player_pile->frame_rows;
        if (i == 0)
            player_pile->x = player_pile->x + 8;
        else if (i == 1)
            player_pile->y = player_pile->y - 14;
        else if (i == 3) {
            player_pile->x = player_pile->x - 8;
            player_pile->y = player_pile->y - 13;
        } else if (i == 4)
            player_pile->y = player_pile->y - 27;
        draw_masked_sprite(player_pile);
        wealth_player_top_pile_x = player_pile->x;
        wealth_player_top_pile_y = player_pile->y;
        player_pile++;
    }
    draw_masked_sprite(&wealth_scale_pan_sprite);
    wealth_glomgold_portrait_sprite.frame = portrait_frame;
    wealth_scrooge_portrait_sprite.frame = portrait_frame;
}

/* The scales swing until they show who is richer, the totals appear, a voice says who won, and the
 * gold sparkles until the player presses fire.
 */
endgame_present_wealth_result()
{
    extern char endgame_comparison_palette;
    struct Sprite *rival_pile;
    struct Sprite *player_pile;
    int sparkle_x;
    int sparkle_y;
    int sparkle_frame;
    int sparkle_side;                   /* 1 the rival's gold, 2 the player's */
    int player_last_pile;
    int rival_last_pile;
    int beam;
    int final_beam;
    int difference;
    int i;
    int step;
    int is_not_held;
    int swing_is_wide;
    int last_beam;
    int first_beam;
    int swings;
    int all_swings;
    int is_dark;
    int to_pixels;

    is_dark = 1;
    to_pixels = 3;
    sparkle_frame = 0;
    sparkle_side = 0;
    step = 1;
    first_beam = RIGHT_DOWN;
    last_beam = LEFT_DOWN;
    is_not_held = 1;
    swing_is_wide = 1;
    rival_last_pile = (rival_banked_cash / DOLLARS_A_PILE > 4L) ? 4 : rival_banked_cash / DOLLARS_A_PILE;
    player_last_pile = (player_banked_cash / DOLLARS_A_PILE > 4L) ? 4 : player_banked_cash / DOLLARS_A_PILE;
    if (rival_banked_cash == 0L)
        rival_last_pile = NO_GOLD;
    if (player_banked_cash == 0L)
        player_last_pile = NO_GOLD;
    difference = rival_last_pile - player_last_pile;
    if (difference < -2)
        final_beam = RIGHT_DOWN;
    else if (difference < 0)
        final_beam = LEANING_RIGHT;
    else if (difference == 0)
        final_beam = LEVEL;
    else if (difference < 3)
        final_beam = LEANING_LEFT;
    else
        final_beam = LEFT_DOWN;
    beam = LEVEL;
    swings = final_beam + 14;
    all_swings = swings;
    if (rival_last_pile == NO_GOLD && player_last_pile == NO_GOLD)
        swings = 0;
    i = 0;
    for (; i <= swings; i++) {
        DRAW_BACKGROUND();
        switch (beam) {
        case RIGHT_DOWN:
            endgame_draw_positioned_sprite_group(wealth_steep_left_x, wealth_steep_high_y, wealth_steep_right_x, wealth_steep_low_y, &wealth_beam_right_down_sprite, 1, rival_last_pile, player_last_pile);
            break;
        case LEANING_RIGHT:
            endgame_draw_positioned_sprite_group(wealth_leaning_left_x, wealth_leaning_high_y, wealth_leaning_right_x, wealth_leaning_low_y, &wealth_beam_leaning_right_sprite, 1, rival_last_pile, player_last_pile);
            break;
        case LEVEL:
            endgame_draw_positioned_sprite_group(wealth_level_left_x, wealth_level_left_y, wealth_level_right_x, wealth_level_right_y, &wealth_beam_level_sprite, 2, rival_last_pile, player_last_pile);
            break;
        case LEANING_LEFT:
            endgame_draw_positioned_sprite_group(wealth_leaning_left_x, wealth_leaning_low_y, wealth_leaning_right_x, wealth_leaning_high_y, &wealth_beam_leaning_left_sprite, 3, rival_last_pile, player_last_pile);
            break;
        case LEFT_DOWN:
            endgame_draw_positioned_sprite_group(wealth_steep_left_x, wealth_steep_low_y, wealth_steep_right_x, wealth_steep_high_y, &wealth_beam_left_down_sprite, 3, rival_last_pile, player_last_pile);
            break;
        default:
            break;
        }
        draw_masked_sprite(&wealth_glomgold_portrait_sprite);
        draw_masked_sprite(&wealth_scrooge_portrait_sprite);
        draw_text(106, 179, "$$$$$$$$$$", 1, 4);
        draw_text(106, 191, "$$$$$$$$$$", 1, 4);
        if (is_dark) {
            switch_display_buffer();
            palette_fade_target = (char *)&endgame_comparison_palette;
            fade_palette_to_target(&endgame_comparison_palette);
            is_dark = 0;
        } else {
            switch_display_buffer();
        }
        if (i < swings) {
            if (i > all_swings / 3 && final_beam > RIGHT_DOWN && final_beam < LEFT_DOWN && beam > RIGHT_DOWN && beam < LEFT_DOWN && swing_is_wide) {
                swing_is_wide = 0;
                last_beam = LEANING_LEFT;
                first_beam = LEANING_RIGHT;
            }
            beam = beam + step;
            if (beam > last_beam) {
                beam = last_beam - 1;
                step = -1;
                play_sound(67);
            } else if (beam < first_beam) {
                beam = first_beam + 1;
                step = 1;
                play_sound(68);
            }
        } else if (i == swings && is_not_held) {
            i = swings - 1;
            is_not_held = 0;
        }
        if (i > all_swings / 3 && i <= 2 * (all_swings / 3))
            ;
        else
            (i > 2 * (all_swings / 3));
    }
    draw_text(106, 179, "          ", 1, 12);
    draw_text(106, 191, "          ", 1, 12);
    switch_display_buffer();
    draw_text(106, 179, "          ", 1, 12);
    draw_text(106, 191, "          ", 1, 12);
    switch_display_buffer();
    endgame_animate_wealth_totals(186, 186, rival_banked_cash, player_banked_cash, 1, 0);
    wealth_scrooge_portrait_sprite.frame = beam;
    wealth_glomgold_portrait_sprite.frame = beam;
    draw_masked_sprite(&wealth_scrooge_portrait_sprite);
    draw_masked_sprite(&wealth_glomgold_portrait_sprite);
    switch_display_buffer();
    if (wealth_glomgold_portrait_sprite.frame == 4) {
        i = 0;
        do {
            wealth_glomgold_portrait_sprite.frame = 4;
            wealth_scrooge_portrait_sprite.frame = 5;
            draw_masked_sprite(&wealth_scrooge_portrait_sprite);
            draw_masked_sprite(&wealth_glomgold_portrait_sprite);
            switch_display_buffer();
            wealth_glomgold_portrait_sprite.frame = 5;
            wealth_scrooge_portrait_sprite.frame = 5;
            draw_masked_sprite(&wealth_scrooge_portrait_sprite);
            draw_masked_sprite(&wealth_glomgold_portrait_sprite);
            switch_display_buffer();
            i++;
        } while (i < 7);
    }
    KEEP_SCREEN_AS_BACKGROUND();
    switch_display_buffer();
    clear_input_direction_and_fire_state();
    FREE_SPRITE(wealth_beam_right_down_sprite);
    FREE_SPRITE(wealth_beam_leaning_right_sprite);
    FREE_SPRITE(wealth_beam_level_sprite);
    FREE_SPRITE(wealth_beam_left_down_sprite);
    FREE_SPRITE(wealth_beam_leaning_left_sprite);
    FREE_SPRITE(wealth_scale_pan_sprite);
    FREE_SPRITE(wealth_glomgold_portrait_sprite);
    FREE_SPRITE(wealth_scrooge_portrait_sprite);
    free_scene_sample_set();
    request_disk(2);
    i = next_random_number() % 5;
    if (player_banked_cash > rival_banked_cash) {
        switch (i) {
        case 0:
        case 1:
            load_scene_sample_set(26);
            break;
        case 2:
        case 3:
            load_scene_sample_set(31);
            break;
        case 4:
        case 5:
            load_scene_sample_set(32);
            break;
        }
    } else {
        switch (i) {
        case 0:
            load_scene_sample_set(29);
            break;
        case 1:
            load_scene_sample_set(33);
            break;
        case 2:
            load_scene_sample_set(35);
            break;
        case 3:
            load_scene_sample_set(36);
            break;
        case 4:
            load_scene_sample_set(37);
            break;
        case 5:
            load_scene_sample_set(38);
            break;
        }
    }
    play_sound(119);
    Delay(300L);
    free_scene_sample_set();
    rival_pile = &wealth_gold_pile_1_sprite[rival_last_pile];
    player_pile = &wealth_gold_pile_1_sprite[player_last_pile];
    for (;;) {
        if (poll_controller_and_keyboard_input() & FIRE) {
            play_sound(BUTTON_SOUND);
            break;
        }
        if (sparkle_frame > 4) {
            sparkle_side = 0;
            sparkle_frame = 0;
        }
        if (next_random_number() % 100 > 50 || sparkle_frame != 0) {
            if (sparkle_frame == 0) {
                DRAW_BACKGROUND();
                switch_display_buffer();
                DRAW_BACKGROUND();
                switch_display_buffer();
                if ((next_random_number() & 1) && rival_last_pile >= 0) {
                    sparkle_side = 1;
                    sparkle_y = rival_pile->frame_rows;
                    sparkle_x = rival_pile->frame_bytes_per_row << to_pixels;
                    sparkle_y = next_random_number() % sparkle_y;
                    if (sparkle_y < (rival_pile->frame_rows >> 1)) {
                        sparkle_x = (rival_pile->frame_bytes_per_row << to_pixels) >> 1;
                        sparkle_x = sparkle_x - 5;
                    } else {
                        sparkle_x = next_random_number() % sparkle_x;
                    }
                    if (sparkle_x < 14)
                        sparkle_x = 14;
                    else if (sparkle_x > (rival_pile->frame_bytes_per_row << to_pixels) - 16)
                        sparkle_x = (rival_pile->frame_bytes_per_row << to_pixels) - 16;
                } else if (player_last_pile >= 0) {
                    sparkle_side = 2;
                    sparkle_y = player_pile->frame_rows;
                    sparkle_x = player_pile->frame_bytes_per_row << 3;
                    sparkle_y = next_random_number() % sparkle_y;
                    if (sparkle_y < (player_pile->frame_rows >> 1)) {
                        sparkle_x = (player_pile->frame_bytes_per_row << to_pixels) >> 1;
                        sparkle_x = sparkle_x - 5;
                    } else {
                        sparkle_x = next_random_number() % sparkle_x;
                    }
                    if (sparkle_x < 14)
                        sparkle_x = 14;
                    else if (sparkle_x > (player_pile->frame_bytes_per_row << to_pixels) - 16)
                        sparkle_x = (player_pile->frame_bytes_per_row << to_pixels) - 16;
                }
            }
            if (sparkle_side == 1 && rival_last_pile >= 0) {
                wealth_sparkle_sprite.x = wealth_rival_top_pile_x + sparkle_x;
                wealth_sparkle_sprite.y = wealth_rival_top_pile_y + sparkle_y;
                wealth_sparkle_sprite.frame = sparkle_frame++;
                if (wealth_sparkle_sprite.x < 0)
                    wealth_sparkle_sprite.x = 0;
                BltBitMap(archive_image_bitmap, (long)(unsigned int)(wealth_sparkle_sprite.x & 0xfff8), (long)wealth_sparkle_sprite.y, active_screen_bitmap,
                           (long)(unsigned int)(wealth_sparkle_sprite.x & 0xfff8), (long)wealth_sparkle_sprite.y, 32L, 18L, 192L, 255L, 0L);
                draw_masked_sprite(&wealth_sparkle_sprite);
            } else if (sparkle_side == 2 && player_last_pile >= 0) {
                wealth_sparkle_sprite.x = wealth_player_top_pile_x + sparkle_x;
                wealth_sparkle_sprite.y = wealth_player_top_pile_y + sparkle_y;
                wealth_sparkle_sprite.frame = sparkle_frame++;
                if (wealth_sparkle_sprite.x < 0)
                    wealth_sparkle_sprite.x = 0;
                BltBitMap(archive_image_bitmap, (long)(unsigned int)(wealth_sparkle_sprite.x & 0xfff8), (long)wealth_sparkle_sprite.y, active_screen_bitmap,
                           (long)(unsigned int)(wealth_sparkle_sprite.x & 0xfff8), (long)wealth_sparkle_sprite.y, 32L, 18L, 192L, 255L, 0L);
                draw_masked_sprite(&wealth_sparkle_sprite);
            }
            switch_display_buffer();
            Delay(5L);
        } else {
            DRAW_BACKGROUND();
            switch_display_buffer();
            Delay(50L);
        }
    }
    clear_input_direction_and_fire_state();
}
