/* Rival overlay (ov14), in original address order: Glomgold's turns. Readability grouping only; no claim
 * of historical source filenames or original object/TU boundaries.
 */

#include "game.h"

extern char rival_current_location, rival_destination_location;
extern unsigned char visited_adventure_kinds;
extern char glomgold_palette[1];
extern long calculate_travel_days();
extern char rival_choose_richest_treasure(), rival_choose_nearest_treasure(), rival_choose_best_paid_treasure();
extern int rival_choose_first_treasure();

#define IS_FREE(place) \
    !map_location_table[place].player_has_treasure && !map_location_table[place].rival_has_treasure

/* One treasure of the rival, when his last journey is over. In the easy game he takes the next free one, in
 * the others he chooses by distance and value; with enough money he goes home. is_meeting is set when he won
 * a race against the player's plane: then he always gets the treasure. */
rival_take_turn(is_meeting)
char is_meeting;
{
    unsigned int chance;
    int unused_1;
    int unused_2;
    int unused_3;
    int unused_4;
    int unused_5;
    int unused_6;
    int half_width;
    int key;

    if (rival_day_counter > game_day || game_day <= 1 || visited_adventure_kinds == 0) {
        if (is_meeting == 0)
            return;
    }

    SetRast(screen_rast_port, 0L);

    if (is_meeting == 0) {
        switch ((long)difficulty_level) {
        case 0:
            if (rival_unbanked_treasure_value > 1000L)
                rival_destination_location = 0;
            else
                rival_destination_location = rival_choose_first_treasure(rival_current_location);
            break;
        case 1:
            if (rival_unbanked_treasure_value > 5000L) {
                rival_destination_location = 0;
            } else if (rival_day_counter & 1) {
                rival_destination_location = rival_choose_nearest_treasure(rival_current_location);
            } else {
                rival_destination_location = rival_choose_richest_treasure(rival_current_location);
            }
            break;
        case 2:
            if (rival_unbanked_treasure_value > 10000L)
                rival_destination_location = 0;
            else
                rival_destination_location = rival_choose_best_paid_treasure(rival_current_location);
            break;
        }
    }

    rival_day_counter += calculate_travel_days(rival_current_location, rival_destination_location);
    if (rival_destination_location != 0) {
        chance = next_random_number() % 100;
        if (chance < 25)
            --rival_day_counter;
        else if (chance < 50)
            ++rival_day_counter;
        else if (chance < 55 && is_meeting == 0)
            rival_unbanked_treasure_value = 0L;

        chance = next_random_number();
        if ((chance & 1) || is_meeting) {
            map_location_table[(long)rival_destination_location].rival_has_treasure = 1;
            rival_unbanked_treasure_value +=
                map_location_table[(long)rival_destination_location].treasure->value;
            load_scene_graphic(10);

            chance = next_random_number();
            if (chance & 1) {
                draw_text(168, 60, "Give it up,", 1, 0);
                draw_text(168, 76, "Scrooge!", 1, 0);
            } else {
                draw_text(168, 60, "You don't have a", 1, 0);
                draw_text(168, 76, "chance, McDuck!", 1, 0);
            }
            draw_text(168, 100, "I've taken the", 1, 0);
            draw_text(168, 116, "treasure from", 1, 0);

            half_width = strlen(map_location_table[(long)rival_destination_location].location->name);
            half_width <<= 2;
            draw_text(224 - half_width, 132,
                      map_location_table[(long)rival_destination_location].location->name, 1, 0);
            draw_text(224 + half_width, 132, ".", 1, 0);
            play_sound(110);
            switch_display_buffer();
            palette_fade_target = glomgold_palette;
            fade_palette_to_target(glomgold_palette);
            clear_input_direction_and_fire_state();

            key = 0;
            while (audio_channel_0_stream != 0L) {
                key = poll_controller_and_keyboard_input();
                if (key & FIRE)
                    break;
                Delay(10L);
                key = 1;
            }
            if (key == 0 && wait_for_fire_input(40))
                play_sound(BUTTON_SOUND);
            fade_palette_to_black();
            play_sound(SCENE_CHANGE_SOUND);
        }
    } else {
        rival_banked_cash += rival_unbanked_treasure_value;
        rival_unbanked_treasure_value = 0L;
    }
    rival_current_location = rival_destination_location;
}

set_rival_journey(from, to)
char from, to;
{
    rival_current_location = from;
    rival_destination_location = to;
}

rival_choose_first_treasure(here)
char here;
{
    int i;

    for (i = 1; i < LOCATIONS; ++i) {
        if (i == here || map_location_table[i].player_has_treasure || map_location_table[i].rival_has_treasure)
            continue;
        break;
    }
    return i;
}
