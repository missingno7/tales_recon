/* Money Bin overlay (ov12): one scene in one function. Readability grouping only; no claim of
 * historical source filenames or original object/TU boundaries.
 */

#include "game.h"

#define DRAW_BACKGROUND_STRIP(left, width) \
    BltBitMap(archive_image_bitmap, left, 0L, active_screen_bitmap, left, 0L, width, 200L, 192L, 255L, 0L)

extern struct Sprite money_bin_coin_heap_sprite;
extern struct Sprite money_bin_dive_splash_sprite;
extern struct Sprite money_bin_diving_board_sprite;
extern struct Sprite money_bin_diving_scrooge_sprite;
extern struct Sprite money_bin_emerging_scrooge_sprite;
extern struct Sprite money_bin_flying_coins_sprite;
extern struct Sprite money_bin_sitting_scrooge_sprite;
extern struct Sprite money_bin_spouting_scrooge_sprite;
extern struct Sprite money_bin_tipped_back_scrooge_sprite;
extern struct Sprite money_bin_waving_scrooge_sprite;
extern char money_bin_scene_palette[1];

/* Scrooge jumps from his diving board into the money. The first time the player presses fire while the
 * board is level, he comes up waving and the result is 1; otherwise he spouts coins and it is 0. The loop
 * steps on before it asks for the fire button, so frame 3 there means that frame 2 is on the screen.
 */
money_bin_scene()
{
    int i;
    int frame;
    char has_bonus;
    long main_archive;
    int won_bonus;

    has_bonus = 0;
    clear_input_direction_and_fire_state();
    SetRast(screen_rast_port, 0L);
    main_archive = arc_file;
    request_disk(1);
    arc_file = Open("DT1:mbin.arc", 1005L);
    arc_read_index(arc_file);
    LoadIT(0, archive_image_bitmap);
    LoadIT(1, &money_bin_diving_scrooge_sprite);
    money_bin_diving_scrooge_sprite.x = 178;
    money_bin_diving_scrooge_sprite.y = 53;
    LoadIT(2, &money_bin_dive_splash_sprite);
    LoadIT(3, &money_bin_flying_coins_sprite);
    LoadIT(4, &money_bin_diving_board_sprite);
    money_bin_diving_board_sprite.x = 186;
    money_bin_diving_board_sprite.y = 94;
    money_bin_diving_board_sprite.frame = 0;
    free_scene_sample_set();
    request_disk(1);
    load_scene_sample_set(12);
    request_disk(1);
    arc_read_index(arc_file);
    DRAW_BACKGROUND();
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    fade_palette_to_black();
    play_sound(38);
    switch_display_buffer();
    palette_fade_target = money_bin_scene_palette;
    fade_palette_to_target(&money_bin_scene_palette);
    DRAW_BACKGROUND();

    for (i = 0, frame = 0; i < 6; i++, frame++) {
        if (frame > 1)
            frame = 0;
        if (frame == 0) {
            money_bin_diving_scrooge_sprite.x = 178;
            money_bin_diving_scrooge_sprite.y = 53;
        } else if (frame == 1) {
            money_bin_diving_scrooge_sprite.x = 179;
            money_bin_diving_scrooge_sprite.y = 53;
        }
        money_bin_diving_scrooge_sprite.frame = frame;
        DRAW_BACKGROUND_STRIP(160L, 160L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(20L);
    }

    for (frame = 2; !(poll_controller_and_keyboard_input() & FIRE); frame++) {
        if (frame > 3)
            frame = 2;
        if (frame == 2) {
            money_bin_diving_scrooge_sprite.x = 178;
            money_bin_diving_scrooge_sprite.y = 53;
            money_bin_diving_board_sprite.frame = 0;
        } else if (frame == 3) {
            money_bin_diving_scrooge_sprite.x = 180;
            money_bin_diving_scrooge_sprite.y = 60;
            money_bin_diving_board_sprite.frame = 1;
        }
        money_bin_diving_scrooge_sprite.frame = frame;
        DRAW_BACKGROUND_STRIP(160L, 160L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(10L);
    }
    if (frame == 3 && money_bin_bonus_triggered == 0) {
        has_bonus = 1;
        money_bin_bonus_triggered = 1;
    }

    play_sound(37);
    money_bin_diving_scrooge_sprite.frame = 4;
    money_bin_diving_scrooge_sprite.x = 176;
    money_bin_diving_scrooge_sprite.y = 73;
    DRAW_BACKGROUND_STRIP(160L, 160L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite.frame = 2;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite.frame = 5;
    money_bin_diving_scrooge_sprite.x = 162;
    money_bin_diving_scrooge_sprite.y = 33;
    DRAW_BACKGROUND_STRIP(160L, 160L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite.frame = 3;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite.frame = 5;
    money_bin_diving_scrooge_sprite.x = 154;
    money_bin_diving_scrooge_sprite.y = 8;
    DRAW_BACKGROUND_STRIP(160L, 160L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    money_bin_diving_board_sprite.frame = 0;
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);

    for (i = 0; i < 5; i++) {
        if (i == 0) {
            money_bin_diving_scrooge_sprite.frame = 6;
            money_bin_diving_scrooge_sprite.x = 131;
            money_bin_diving_scrooge_sprite.y = 1;
        } else if (i == 1) {
            money_bin_diving_scrooge_sprite.x = 112;
            money_bin_diving_scrooge_sprite.y = 1;
        } else if (i == 2) {
            money_bin_diving_scrooge_sprite.frame = 7;
            money_bin_diving_scrooge_sprite.x = 106;
            money_bin_diving_scrooge_sprite.y = 19;
        } else if (i == 3) {
            money_bin_diving_scrooge_sprite.x = 105;
            money_bin_diving_scrooge_sprite.y = 39;
        } else {
            money_bin_diving_scrooge_sprite.x = 105;
            money_bin_diving_scrooge_sprite.y = 65;
        }
        DRAW_BACKGROUND_STRIP(104L, 160L);
        draw_masked_sprite(&money_bin_diving_scrooge_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    money_bin_diving_scrooge_sprite.frame = 8;
    money_bin_diving_scrooge_sprite.x = 99;
    money_bin_diving_scrooge_sprite.y = 92;
    DRAW_BACKGROUND_STRIP(88L, 80L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_diving_scrooge_sprite.frame = 9;
    money_bin_diving_scrooge_sprite.x = 113;
    money_bin_diving_scrooge_sprite.y = 89;
    DRAW_BACKGROUND_STRIP(88L, 80L);
    draw_masked_sprite(&money_bin_diving_scrooge_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    money_bin_dive_splash_sprite.x = 109;
    money_bin_dive_splash_sprite.y = 119;
    DRAW_BACKGROUND_STRIP(88L, 80L);
    draw_masked_sprite(&money_bin_dive_splash_sprite);
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    Delay(5L);
    play_sound(7);

    for (i = 0; i < 6; i++) {
        if (i == 0) {
            money_bin_flying_coins_sprite.x = 109;
            money_bin_flying_coins_sprite.y = 110;
        } else if (i == 1) {
            money_bin_flying_coins_sprite.x = 104;
            money_bin_flying_coins_sprite.y = 114;
        } else if (i == 2) {
            money_bin_flying_coins_sprite.x = 101;
            money_bin_flying_coins_sprite.y = 119;
        } else if (i == 3) {
            money_bin_flying_coins_sprite.x = 96;
            money_bin_flying_coins_sprite.y = 120;
        } else if (i == 4) {
            money_bin_flying_coins_sprite.x = 92;
            money_bin_flying_coins_sprite.y = 124;
        } else {
            money_bin_flying_coins_sprite.x = 94;
            money_bin_flying_coins_sprite.y = 133;
        }
        DRAW_BACKGROUND_STRIP(88L, 80L);
        draw_masked_sprite(&money_bin_flying_coins_sprite);
        draw_masked_sprite(&money_bin_diving_board_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    DRAW_BACKGROUND();
    draw_masked_sprite(&money_bin_diving_board_sprite);
    switch_display_buffer();
    DRAW_BACKGROUND();
    draw_masked_sprite(&money_bin_diving_board_sprite);
    KEEP_SCREEN_AS_BACKGROUND();
    FREE_SPRITE(money_bin_diving_scrooge_sprite);
    FREE_SPRITE(money_bin_dive_splash_sprite);
    FREE_SPRITE(money_bin_diving_board_sprite);
    FREE_SPRITE(money_bin_flying_coins_sprite);
    request_disk(1);
    LoadIT(5, &money_bin_emerging_scrooge_sprite);
    LoadIT(6, &money_bin_sitting_scrooge_sprite);
    play_sound(2);

    for (i = 0; i < 6; i++) {
        money_bin_emerging_scrooge_sprite.frame = i;
        if (i == 0) {
            money_bin_emerging_scrooge_sprite.x = 39;
            money_bin_emerging_scrooge_sprite.y = 104;
        } else if (i == 1) {
            money_bin_emerging_scrooge_sprite.x = 40;
            money_bin_emerging_scrooge_sprite.y = 114;
        } else if (i == 2) {
            money_bin_emerging_scrooge_sprite.x = 44;
            money_bin_emerging_scrooge_sprite.y = 118;
        } else if (i == 3) {
            money_bin_emerging_scrooge_sprite.x = 48;
            money_bin_emerging_scrooge_sprite.y = 98;
        } else if (i == 4) {
            money_bin_emerging_scrooge_sprite.x = 64;
            money_bin_emerging_scrooge_sprite.y = 91;
        } else {
            money_bin_emerging_scrooge_sprite.x = 68;
            money_bin_emerging_scrooge_sprite.y = 94;
        }
        DRAW_BACKGROUND_STRIP(32L, 160L);
        draw_masked_sprite(&money_bin_emerging_scrooge_sprite);
        switch_display_buffer();
        Delay(5L);
    }

    DRAW_BACKGROUND_STRIP(32L, 160L);
    money_bin_sitting_scrooge_sprite.x = 75;
    money_bin_sitting_scrooge_sprite.y = 96;
    draw_masked_sprite(&money_bin_sitting_scrooge_sprite);
    switch_display_buffer();
    Delay(5L);
    FREE_SPRITE(money_bin_emerging_scrooge_sprite);

    if (has_bonus) {
        FREE_SPRITE(money_bin_sitting_scrooge_sprite);
        request_disk(1);
        LoadIT(7, &money_bin_waving_scrooge_sprite);
        money_bin_waving_scrooge_sprite.x = 75;
        money_bin_waving_scrooge_sprite.y = 98;
        for (i = 0, frame = 0; i < 14; i++, frame++) {
            if (frame > 1)
                frame = 0;
            money_bin_waving_scrooge_sprite.frame = frame;
            DRAW_BACKGROUND_STRIP(32L, 160L);
            draw_masked_sprite(&money_bin_waving_scrooge_sprite);
            switch_display_buffer();
            Delay(5L);
        }
        FREE_SPRITE(money_bin_waving_scrooge_sprite);
        won_bonus = 1;
        play_sound(32);
    } else {
        request_disk(1);
        LoadIT(8, &money_bin_coin_heap_sprite);
        LoadIT(9, &money_bin_tipped_back_scrooge_sprite);
        LoadIT(10, &money_bin_spouting_scrooge_sprite);
        money_bin_coin_heap_sprite.x = 81;
        money_bin_coin_heap_sprite.y = 139;
        money_bin_tipped_back_scrooge_sprite.x = 86;
        money_bin_tipped_back_scrooge_sprite.y = 73;
        money_bin_spouting_scrooge_sprite.x = 86;
        money_bin_spouting_scrooge_sprite.y = 74;
        play_sound(64);
        for (i = 0; i < 14; i++) {
            DRAW_BACKGROUND_STRIP(32L, 160L);
            if (i < 7) {
                money_bin_tipped_back_scrooge_sprite.frame = i;
                draw_masked_sprite(&money_bin_tipped_back_scrooge_sprite);
                draw_masked_sprite(&money_bin_coin_heap_sprite);
            } else {
                money_bin_spouting_scrooge_sprite.frame = i;
                draw_masked_sprite(&money_bin_spouting_scrooge_sprite);
                draw_masked_sprite(&money_bin_coin_heap_sprite);
            }
            switch_display_buffer();
        }
        DRAW_BACKGROUND_STRIP(32L, 160L);
        money_bin_sitting_scrooge_sprite.x = 75;
        money_bin_sitting_scrooge_sprite.y = 96;
        draw_masked_sprite(&money_bin_sitting_scrooge_sprite);
        switch_display_buffer();
        FREE_SPRITE(money_bin_sitting_scrooge_sprite);
        Delay(5L);
        FREE_SPRITE(money_bin_coin_heap_sprite);
        FREE_SPRITE(money_bin_tipped_back_scrooge_sprite);
        FREE_SPRITE(money_bin_spouting_scrooge_sprite);
        won_bonus = 0;
    }

    Close(arc_file);
    arc_file = main_archive;
    request_disk(1);
    arc_read_index(arc_file);
    clear_input_direction_and_fire_state();
    free_scene_sample_set();
    return won_bonus;
}
