/* Contest overlay (ov03), in original address order: thirty days in which Scrooge and the rival collect
 * treasures. Readability grouping only; no claim of historical source filenames or original object/TU
 * boundaries.
 */

#include "game.h"

#define LAST_DAY 30
#define MAP_WITH_PLANE 36
#define TIME_IS_OVER 37

/* result after a turn in which nothing happened. */
#define NO_TURN -5

extern int contest_unused_46f6;
extern char contest_unused_46df;
extern unsigned char visited_adventure_kinds;
extern char launchpad_hangar_palette[1], glomgold_palette[1], gyro_palette[1], treasure_found_palette[1];

extern int InitAV(), shutdown_av(), FreeSprite();
extern int play_opening(), choose_difficulty(), invest_load_market_data(), start_contest_tables();
extern int office_select_destination(), map_select_destination(), money_bin_scene(), invest_run_office_menu();
extern int plane_scene(), run_location_overlay(), set_rival_journey(), rival_take_turn(), invest_update_daily_market();
extern int show_contest_magazine_cover(), show_contest_ending_scene(), ask_play_again(), show_closing_credits();
extern int endgame_show_wealth_comparison();
long calculate_travel_days();

#define SHOW_MESSAGE(palette, polls) \
    switch_display_buffer(); \
    palette_fade_target = palette; \
    fade_palette_to_target(palette); \
    if (wait_for_fire_input(polls)) \
        play_sound(BUTTON_SOUND)

run_game()
{
    InitAV();
    play_contests();
    shutdown_av("");
}

/* Contest after contest until the player has enough. A contest is a loop over places: the numbers above the
 * locations of the map are rooms of the office. FreeSeg gives the memory of an overlay back. */
play_contests()
{
    char place;
    int has_enough;
    int contest_is_over;
    int days;
    int i;
    int choice;
    int result;
    unsigned int chance;
    char security_must_ask[13];
    char last_map;
    char rival_flies;

    result = 0;
    request_disk(1);
    arc_file = Open("DT1:main.arc", 1005L);
    contest_unused_46f6++;
    arc_read_index(arc_file);
    main_arc_file_handle = arc_file;
    i = 0;
    do {
        FreeSprite((long)i);
        i++;
    } while (i < 8);
    play_opening();
    input_fire_action_capture_enabled = 0;
    free_scene_sample_set();
    FreeSeg(play_opening);
    choose_difficulty();
    has_enough = 0;
    while (!has_enough) {

        bombastium_location_index = 0;
        matter_transmitter_unlocked = 0;
        matter_transmitter_selected = 0;
        visited_adventure_kinds = 0;
        game_day = 1;
        contest_unused_46df = 0;
        total_money = 0;
        player_banked_cash = 0;
        rival_unbanked_treasure_value = 0;
        rival_banked_cash = 0;
        rival_day_counter = 1;
        invest_load_market_data();
        start_contest_tables();
        FreeSeg(play_opening);
        current_location = OFFICE;
        place = OFFICE;
        security_must_ask[0] = 1;
        i = 0;
        do {
            FreeSprite((long)i);
            i++;
        } while (i < 8);
        money_bin_bonus_triggered = 0;
        contest_is_over = 0;
        while (contest_is_over == 0) {
            switch (place) {
            case OFFICE:
                game_day += calculate_travel_days(current_location, place);
                current_location = OFFICE;
                if (game_day <= LAST_DAY) {
                    place = office_select_destination();
                    FreeSeg(office_select_destination);
                } else {
                    place = 0;
                }
                break;

            case 0:
                money_bin_bonus_triggered = 0;
                game_day += calculate_travel_days(current_location, place);
                current_location = 0;
                bank_cash_and_settle_rival();
                if (game_day >= LAST_DAY)
                    contest_is_over = 1;
                else
                    place = MAP_WITH_PLANE;
                break;

            case TIME_IS_OVER:
                current_location = TIME_IS_OVER;
                game_day = LAST_DAY;
                place = 0;
                break;

            case MAP_WITH_PLANE:
                place = map_select_destination(0, security_must_ask);
                last_map = MAP_WITH_PLANE;
                FreeSeg(map_select_destination);
                result = NO_TURN;
                break;

            case CONTROL_CENTER:
                place = map_select_destination(1, security_must_ask);
                last_map = CONTROL_CENTER;
                FreeSeg(map_select_destination);
                break;

            case MONEY_BIN:
                result = money_bin_scene();
                load_scene_graphic(9);
                if (result != 0) {
                    draw_text(176, 60, "It must be", 1, 0);
                    draw_text(176, 76, "your lucky day!", 1, 0);
                    draw_text(176, 92, "That rare coin", 1, 0);
                    draw_text(176, 108, "is worth $1000!", 1, 0);
                    total_money += 1000;
                } else {
                    draw_text(184, 60, "Mr. McDuck,", 1, 0);
                    draw_text(184, 76, "don't forget", 1, 0);
                    draw_text(184, 92, "about the", 1, 0);
                    draw_text(184, 108, "contest!", 1, 0);
                }
                SHOW_MESSAGE(invest_trade_confirmation_palette, 50);
                fade_palette_to_black();
                FreeSeg(money_bin_scene);
                place = OFFICE;
                break;

            case INVESTMENTS:
                invest_run_office_menu();
                FreeSeg(invest_run_office_menu);
                place = OFFICE;
                break;

            default:
                money_bin_bonus_triggered = 0;
                if (map_location_table[place].player_has_treasure != 0) {
                    load_scene_graphic(3);
                    draw_text(168, 60, "Uh...", 1, 0);
                    draw_text(168, 76, "Gee, Mr. McD,", 1, 0);
                    draw_text(168, 92, "you already have", 1, 0);
                    draw_text(168, 108, "that treasure.", 1, 0);
                    draw_text(168, 132, "Why don't I", 1, 0);
                    draw_text(168, 148, "take you to", 1, 0);
                    draw_text(168, 164, "somewhere else?", 1, 0);
                    SHOW_MESSAGE(launchpad_hangar_palette, 80);
                    fade_palette_to_black();
                    place = last_map;
                    break;
                }
                if (map_location_table[place].rival_has_treasure != 0) {
                    load_scene_graphic(10);
                    draw_text(168, 60, "Hah! You're too", 1, 0);
                    draw_text(168, 76, " late Scrooge!", 1, 0);
                    draw_text(168, 100, " This treasure", 1, 0);
                    draw_text(168, 116, "   is mine!", 1, 0);
                    play_sound(110);
                    switch_display_buffer();
                    palette_fade_target = glomgold_palette;
                    fade_palette_to_target(glomgold_palette);
                    clear_input_direction_and_fire_state();
                    i = 0;
                    while (audio_channel_0_stream != 0) {
                        i = poll_controller_and_keyboard_input();
                        if (i & FIRE)
                            break;
                        Delay(5L);
                        i = 1;
                    }
                    if (i == 0) {
                        if (wait_for_fire_input(40))
                            play_sound(BUTTON_SOUND);
                    }
                    fade_palette_to_black();
                    play_sound(SCENE_CHANGE_SOUND);
                    WAIT_FOR_SOUND();
                    play_sound(NO_SOUND);
                    place = last_map;
                    break;
                }
                i = (char)calculate_travel_days(current_location, place);
                if (i != 0) {
                    if (matter_transmitter_selected != 0) {
                        chance = next_random_number() % 100;
                        if ((unsigned int)chance > (unsigned int)((difficulty_level + 1) << 3)) {
                            game_day += calculate_travel_days(current_location, place);
                            play_sound(NO_SOUND);
                            Delay(5L);
                            play_sound(84);
                        } else {
                            play_sound(NO_SOUND);
                            Delay(5L);
                            play_sound(69);
                            WAIT_FOR_SOUND();
                            i = 1;
                            do {
                                if (map_location_table[i].player_has_treasure == 0 &&
                                    map_location_table[i].rival_has_treasure == 0) {
                                    place = i;
                                    break;
                                }
                                i++;
                            } while (i < LOCATIONS);
                            load_scene_graphic(2);
                            draw_text(168, 60, "The Atomic Matter", 1, 0);
                            draw_text(168, 76, "Transmitter ", 1, 0);
                            draw_text(168, 92, "malfunctioned", 1, 0);
                            draw_text(168, 108, "and sent you to", 1, 0);
                            i = strlen(map_location_table[place].location->name);
                            i = i << 2;
                            draw_text(232 - i, 124, map_location_table[place].location->name, 1, 0);
                            draw_text(i + 232, 124, ".", 1, 0);
                            SHOW_MESSAGE(gyro_palette, 60);
                            fade_palette_to_black();
                            game_day += calculate_travel_days(current_location, place);
                        }
                    } else {
                        days = (char)calculate_travel_days(current_location, place);
                        load_scene_graphic(3);
                        play_sound(SCENE_CHANGE_SOUND);
                        WAIT_FOR_SOUND();
                        play_sound(NO_SOUND);
                        free_scene_sample_set();
                        request_disk(1);
                        i = next_random_number() % 3;
                        switch (i) {
                        case 0:
                            load_scene_sample_set(3);
                            draw_text(168, 60, "Launchpad McQuack,", 1, 0);
                            draw_text(168, 76, "Flying Ace...", 1, 0);
                            draw_text(168, 92, "At your service!", 1, 0);
                            break;
                        case 1:
                            load_scene_sample_set(13);
                            draw_text(168, 60, "Ready to", 1, 0);
                            draw_text(168, 76, "hit the skies,", 1, 0);
                            draw_text(168, 92, "Mr. McD!", 1, 0);
                            break;
                        case 2:
                            load_scene_sample_set(14);
                            draw_text(168, 60, "Ready to", 1, 0);
                            draw_text(168, 76, "take off,", 1, 0);
                            draw_text(168, 92, "Mr. McD!", 1, 0);
                            break;
                        }

                        request_disk(1);
                        arc_read_index(arc_file);
                        switch_display_buffer();
                        palette_fade_target = launchpad_hangar_palette;
                        fade_palette_to_target(launchpad_hangar_palette);
                        play_sound(119);
                        WAIT_FOR_SOUND();
                        free_scene_sample_set();
                        switch (difficulty_level) {
                        case 0:
                            i = 25;
                            break;
                        case 1:
                            i = 50;
                            break;
                        case 2:
                            i = 75;
                            break;
                        }
                        chance = next_random_number() % 100;
                        rival_flies = 0;
                        if ((unsigned int)chance < (unsigned int)i) {
                            if (map_location_table[place].rival_has_treasure == 0) {
                                rival_flies = 1;
                                set_rival_journey(current_location, place);
                            }
                        }

                        FreeSeg(play_opening);
                        FreeSeg(office_select_destination);
                        result = plane_scene(days, rival_flies);
                        FreeSeg(plane_scene);
                        fade_palette_to_black();
                        if (result == 0 && rival_flies == 0) {
                            load_scene_graphic(2);
                            draw_text(168, 60, "Sorry, Mr. McDuck,", 1, 0);
                            draw_text(168, 76, "but it will take", 1, 0);
                            draw_text(168, 92, "2 days to fix", 1, 0);
                            draw_text(168, 108, "the plane.", 1, 0);
                            game_day += 2;
                            SHOW_MESSAGE(gyro_palette, 60);
                            fade_palette_to_black();
                            if (total_money > 0) {
                                chance = next_random_number();
                                chance = chance % 10;
                                switch (chance) {
                                case 0:
                                case 1:
                                    chance = 0;
                                    break;
                                case 2:
                                case 3:
                                case 4:
                                    chance = total_money >> 3;
                                    break;
                                case 5:
                                case 6:
                                case 7:
                                    chance = total_money >> 2;
                                    break;
                                case 8:
                                case 9:
                                    chance = total_money >> 1;
                                    break;
                                }
                                load_scene_graphic(9);
                                draw_text(168, 44, "I've searched the", 1, 0);
                                draw_text(168, 60, "wreckage for your", 1, 0);
                                draw_text(168, 76, "treasure, and I'm", 1, 0);
                                if (chance == 0) {
                                    draw_text(168, 92, "happy to report", 1, 0);
                                    draw_text(168, 108, "that nothing", 1, 0);
                                } else {
                                    draw_text(168, 92, "sorry to report", 1, 0);
                                    draw_text(168, 108, "that $", 1, 0);
                                    draw_decimal_value(216, 108, (long)chance, 1, 0, 0);
                                    total_money -= chance;
                                }
                                draw_text(168, 124, "was lost in", 1, 0);
                                draw_text(168, 140, "the crash!", 1, 0);
                                SHOW_MESSAGE(invest_trade_confirmation_palette, 100);
                                fade_palette_to_black();
                            }
                        } else if (rival_flies != 0 && result == 0) {
                            rival_take_turn(1);
                            FreeSeg(rival_take_turn);
                            current_location = place;
                            place = MAP_WITH_PLANE;
                            result = NO_TURN;
                            break;
                        }
                    }
                }
                current_location = place;
                if (game_day > LAST_DAY)
                    break;
                result = run_location_overlay(current_location);
                game_day += 1;
                if (result != 0) {
                    if (minigame_cash_winnings != 0) {
                        minigame_cash_winnings = 0;
                        request_disk(1);
                        arc_read_index(arc_file);
                    } else {
                        free_scene_sample_set();
                        choice = next_random_number() % 3;
                        request_disk(2);
                        switch (choice) {
                        case 0:
                            load_scene_sample_set(11);
                            choice = 119;
                            break;
                        case 1:
                            load_scene_sample_set(11);
                            choice = 39;
                            break;
                        case 2:
                            load_scene_sample_set(24);
                            choice = 73;
                            break;
                        }
                        arc_file = main_arc_file_handle;
                        load_scene_graphic(6);
                        draw_text(168, 60, "Congratulations!", 1, 0);
                        draw_text(168, 76, "You have acquired", 1, 0);
                        draw_text(168, 92, "another valuable", 1, 0);
                        draw_text(168, 108, "   treasure!", 1, 0);
                        i = map_location_table[current_location].treasure->value;
                        total_money += i;
                        draw_text(208, 128, "$", 1, 0);
                        draw_decimal_value(216, 128, (long)i, 1, 0, 0);
                        fade_palette_to_black();
                        switch_display_buffer();
                        palette_fade_target = treasure_found_palette;
                        fade_palette_to_target(treasure_found_palette);
                        play_sound(choice);
                        palette_cycle_callback_index = 1;
                        palette_cycle_countdown_step = 8;
                        if (wait_for_fire_input(40))
                            play_sound(BUTTON_SOUND);
                        palette_cycle_countdown_step = 0;
                        palette_cycle_callback_index = 0;
                        free_scene_sample_set();
                    }
                    fade_palette_to_black();
                    map_location_table[current_location].player_has_treasure = 1;
                    if (current_location == bombastium_location_index) {
                        matter_transmitter_unlocked = 1;
                        load_scene_graphic(2);
                        draw_text(160, 16, "Now that you", 1, 0);
                        draw_text(160, 32, "have found", 1, 0);
                        draw_text(160, 48, "bombastium I", 1, 0);
                        draw_text(160, 64, "can build you", 1, 0);
                        draw_text(160, 80, "a matter transmitter", 1, 0);
                        draw_text(160, 96, "you can use", 1, 0);
                        draw_text(160, 112, "next time you're", 1, 0);
                        draw_text(160, 128, "in the office", 1, 0);
                        draw_text(160, 146, "to transport", 1, 0);
                        draw_text(160, 162, "yourself to any", 1, 0);
                        draw_text(160, 180, "destination.", 1, 0);
                        fade_palette_to_black();
                        switch_display_buffer();
                        palette_fade_target = gyro_palette;
                        fade_palette_to_target(gyro_palette);
                        play_sound(84);
                        if (wait_for_fire_input(100))
                            play_sound(BUTTON_SOUND);
                        fade_palette_to_black();
                    }
                } else {
                    request_disk(1);
                    arc_file = main_arc_file_handle;
                    arc_read_index(arc_file);
                }
                place = MAP_WITH_PLANE;
                break;
            }
            if (game_day > LAST_DAY) {
                place = 0;
                current_location = 0;
            } else if (result != NO_TURN) {
                rival_take_turn(0);
                FreeSeg(rival_take_turn);
                invest_update_daily_market();
                FreeSeg(invest_update_daily_market);
            }
        }

        if (rival_banked_cash > player_banked_cash) {
            show_contest_magazine_cover(0);
            show_contest_ending_scene(0);
        } else {
            show_contest_magazine_cover(1);
            show_contest_ending_scene(1);
        }
        free_scene_sample_set();
        request_disk(1);
        load_scene_sample_set(0);
        request_disk(1);
        arc_read_index(arc_file);
        has_enough = ask_play_again();
        if (has_enough == 0) {
            choose_difficulty();
        }
        play_sound(NO_SOUND);
    }
    show_closing_credits();
    contest_unused_46f6--;
}

/* Home at the money bin: only money that has arrived there counts at the end. */
bank_cash_and_settle_rival()
{
    SetRast(screen_rast_port, 0L);
    player_banked_cash += total_money;
    if (game_day >= LAST_DAY)
        rival_banked_cash += rival_unbanked_treasure_value;
    endgame_show_wealth_comparison();
    FreeSeg(endgame_show_wealth_comparison);
    total_money = 0L;
    SetRast(screen_rast_port, 0L);
    switch_display_buffer();
}

/* One to three days, by the shortest way on a map that goes on at its edges: 272 pixels around the world
 * and 140 from top to bottom. */
long calculate_travel_days(from, to)
int from, to;
{
    long distance, other_distance;
    int x1, x2, y1, y2, unused0, unused1;

    if (from == to)
        return 0L;
    if (from == OFFICE) {
        x1 = 56;
        y1 = 64;
    } else {
        x1 = map_location_table[from].location->map_x;
        y1 = map_location_table[from].location->map_y;
    }
    if (to == OFFICE) {
        x2 = 56;
        y2 = 64;
    } else {
        x2 = map_location_table[to].location->map_x;
        y2 = map_location_table[to].location->map_y;
    }

    distance = squared_distance(x1, x2, y1, y2);
    if (x1 < x2)
        other_distance = squared_distance(x1 + 272, x2, y1, y2);
    else
        other_distance = squared_distance(x1, x2 + 272, y1, y2);
    if (other_distance < distance)
        distance = other_distance;

    if (y1 < y2)
        other_distance = squared_distance(x1, x2, y1 + 140, y2);
    else
        other_distance = squared_distance(x1, x2, y1, y2 + 140);
    if (other_distance < distance)
        distance = other_distance;

    if (x1 < x2)
        x1 += 272;
    else
        x2 += 272;
    if (y1 < y2)
        y1 += 140;
    else
        y2 += 140;
    other_distance = squared_distance(x1, x2, y1, y2);
    if (other_distance < distance)
        distance = other_distance;

    distance = distance / 6606L + 1L;
    if (distance > 3L)
        distance = 3L;
    return distance;
}
