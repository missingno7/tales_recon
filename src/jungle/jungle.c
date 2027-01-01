/* Jungle overlay (ov11), in original address order: the nephews' way through the trees to the
 * treasure. Readability grouping only; no claim of historical source filenames or original
 * object/TU boundaries.
 *
 * The world is 24 columns of 53 pixels with three rows of branches, and a river below them. Its
 * parts are kept by screen part, 104 pixels each. Things are drawn only when something touched
 * their place: a redraw function gives them passes to be drawn (two, one for each bitmap) and
 * queues the background below them.
 */

#include "game.h"

/* What the player does. The number of a state is also the number of its animation. */
#define WALK 1
#define FALL 2
#define JUMP_OFF 3
#define LEAP 4
#define STAND 5
#define SPLASH 6
#define LOST 7
#define HANG 8
#define DUCK 10
#define CLIMB_FROM_HIPPO 12
#define CLIMB_TO_RIVER 13
#define KNOCKED 14
#define REACH_LEFT 16
#define REACH_RIGHT 17
#define JUMP 18
#define REACH_UP 19
#define CLIMB_UP 20
#define CLIMB_DOWN 21
#define BITTEN 45

/* What a monkey does. It waits high in its tree or where it can see the player. */
#define MONKEY_CLIMBS_UP 11
#define MONKEY_CLIMBS_DOWN 12
#define MONKEY_WAITS 13
#define MONKEY_IS_AWAY 14
#define MONKEY_THROWS 15
#define MONKEY_IS_ABOVE 16
#define MONKEY_THROWS_DOWN 17
#define MONKEY_LAUGHS 18

/* The other animations. */
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define TWIG_AT_REST 14
#define TWIG_BENT 18
#define TWIG_SNAPS 19
#define SNAKE_WAITS 20
#define SNAKE_BITES 45

/* Whose animation it is, and who asks for a redraw. */
#define BY_CAMERA 0
#define OF_MONKEY 2
#define OF_TILE 2
#define OF_PLATFORM 3
#define OF_VINE 4
#define OF_TWIG 5
#define OF_HIPPO 6
#define OF_MONKEY_BACKGROUND 7
#define OF_SNAKE 8
#define OF_TREASURE 9
#define OF_PLAYER 10
#define OF_COCONUT 11
#define OF_BIRD 12
#define TWIG_ANIMATION 11
#define PLATFORM_ANIMATION 24
#define BIRD_ANIMATION 33

/* Kinds of the things that float in the river. */
#define HIPPO 18
#define WATER_RING 17
#define RISING 2
#define SINKING 3

#define COLUMN_WIDTH 53
#define PART_WIDTH 104
#define HIPPO_DISTANCE 128
#define PLAY_HEIGHT 176

/* The player's middle, and the row of the map his feet are in. */
#define PLAYER_MIDDLE_X ((8 >> jg_player_faces_right) + jg_player_x)
#define PLAYER_FEET_ROW ((jg_player_y + 14) >> 5)
#define FIND_PLAYER_ON_MAP() \
    jg_player_column = PLAYER_MIDDLE_X / COLUMN_WIDTH; \
    jg_player_row = (jg_player_y - 16) >> 5

/* The first of two int arguments a function takes as one long. */
#define X_OF(place) ((int *)&place)[0]

/* A frame number is a char, a depth is an int. */
#define LOW_BYTE(value) (((unsigned char *)&value)[1] + 0)

/* The low byte of jg_player_steps_with_left_foot. */
#define LEFT_FOOT ((char *)&jg_player_steps_with_left_foot)[1]

/* The level's text: a letter with a number of rows, then the rows. */
#define NEXT_LINE(line) line = find_character(line, '\n') + 1

/* One picture of an animation. The tilt is the slope of a platform. */
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};

struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};

/* The things in one part of the world, by their number; 0 is none. */
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};

/* A branch of the map: leaves, or a platform that tilts under the player. */
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};

struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};

struct Hippo {
    int unused;
    int y;
    int is_there, kind;
    int width, height;
    int depth, depths;
    int movement;
    int restlessness;
    int x, previous_x, drawn_y, previous_y;
    int draws, redrawn_by;
};

struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};

struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};

struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};

struct Goal {
    int column, row;
    int x, y;
    int draws;
};

struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};

struct Level {
    int length;
    char *text;
};

extern int jg_level_number, jg_level_finished, jg_attempt_number;
extern struct Level *jg_level_record;
extern char jg_level_text[4000];
extern int jg_level_text_length;
extern int jg_input_action;

/* The camera. */
extern int jg_camera_x, jg_camera_target_x, jg_drawn_camera_x, jg_unused_8a40;
extern int jg_camera_is_scrolling, jg_camera_goes_right, jg_camera_arrived;
extern int jg_camera_stops[13];
extern int jg_full_redraw_countdown;
extern long jg_scrolling_bitmap;
extern struct Rectangle jg_restore_queue[40];

/* The player. */
extern int jg_player_state, jg_player_state_is_new, jg_player_faces_right;
extern int jg_player_x, jg_player_y, jg_player_column, jg_player_row;
extern int jg_player_erase_x, jg_player_erase_y, jg_player_previous_x, jg_player_previous_y;
extern struct Sprite *jg_player_sprite, *jg_player_previous_sprite, *jg_player_erase_sprite;
extern struct Step *jg_player_step;
extern int jg_player_step_index, jg_player_step_last, jg_player_step_duration;
extern int jg_player_steps_with_left_foot;
extern int jg_player_on_platform, jg_ridden_platform, jg_platform_shift_x, jg_platform_shift_y;
extern int jg_player_on_hippo, jg_ridden_hippo, jg_ridden_hippo_y;
extern int jg_held_vine, jg_vine_pause;
extern int jg_ticks_since_bird;

/* The world. */
extern struct ScreenPart jg_screen_parts[13];
extern int jg_tile_map[41][4];
extern struct Tile jg_tiles[40];
extern int jg_tile_has_diamond[40];
extern int jg_tile_count, jg_tiles_need_positions;
extern int jg_right_boundaries[40], jg_left_boundaries[40];
extern struct Monkey jg_monkeys[6];
extern int jg_monkey_period, jg_monkey_side_step, jg_monkey_chances[3];
extern int jg_coconut_thrower, jg_coconut_has_left_hand, jg_coconut_sound_is_due;
extern struct Hippo jg_hippos[24];
extern int jg_hippo_count, jg_first_hippo, jg_hippo_turn_chance, jg_river_offset, jg_river_wait;
extern struct Twig jg_twigs[5];
extern int jg_twig_rest_chance, jg_twig_snap_chance, jg_twig_period, jg_twig_countdown;
extern struct Vine jg_vines[10];
extern int jg_vine_in_column[40];
extern struct Snake jg_snakes[6];
extern struct Goal jg_treasures[3];
extern struct Animation jg_bird_animation;
extern int jg_bird_state, jg_bird_wait_ticks;
extern int jg_bird_x, jg_bird_y, jg_bird_previous_x, jg_bird_previous_y, jg_bird_erase_x, jg_bird_erase_y;
extern int jg_sine_table[64], jg_cosine_table[64];

/* Pictures and animations. */
extern struct Sprite *jg_nephew_narrow_sprite, *jg_nephew_wide_sprite, *jg_nephew_action_sprite, *jg_splash_sprite;
extern struct Sprite *jg_tree_bitmap, *jg_foliage_sprite, *jg_platform_sprite, *jg_diamond_sprite;
extern struct Sprite *jg_monkey_sprite, *jg_coconut_sprite, *jg_twig_sprite, *jg_snake_sprite, *jg_bird_sprite;
extern struct Sprite *jg_hippo_sprite, *jg_water_effect_sprite, *jg_treasure_sprite;
extern struct Sprite *jg_life_cap_sprite, *jg_day_calendar_sprite, *jg_money_panel_sprite;
extern struct Step jg_walk_right_steps[10], jg_walk_left_steps[10], jg_leap_right_steps[8], jg_leap_left_steps[8];
extern struct Step jg_duck_right_steps[3], jg_duck_left_steps[3], jg_climb_from_hippo_steps[7], jg_climb_to_river_steps[7];
extern struct Step jg_stand_steps[5], jg_jump_off_right_steps[9], jg_jump_off_left_steps[9];
extern struct Step jg_reach_right_steps[2], jg_reach_left_steps[2], jg_reach_up_steps[3], jg_knocked_steps[1];
extern struct Step jg_jump_left_steps[5], jg_jump_right_steps[5], jg_splash_steps[5];
extern struct Step jg_climb_up_steps[7], jg_climb_down_steps[7], jg_platform_steps[6], jg_bird_steps[4];
extern struct Step jg_twig_unused_steps[3], jg_twig_snap_steps[3], jg_twig_steps[4], jg_snake_steps[6];
extern struct Step jg_monkey_climb_up_steps[2], jg_monkey_wait_steps[1], jg_monkey_climb_down_steps[2];
extern struct Step jg_monkey_throw_steps[3], jg_monkey_laugh_steps[12], jg_monkey_throw_down_steps[5];

extern long find_character();
extern long AllocBM();
extern int RectFill();
extern char jungle_scene_palette[1];
extern int jg_nephew_colours[4];
extern long jg_saved_arc_file;
extern int jg_animation_is_at_last_step();
extern long squared_distance_long();

/* Plays one level. Returns 1 when the nephews reached the treasure, and 0 after three lost attempts. */
jg_run(level)
int level;
{
    int i;
    int unused;
    int first;
    int end;
    struct ScreenPart *part;
    int is_dark;
    char unused_too[200];

    is_dark = 1;
    jg_level_number = level;
    SetRast(screen_rast_port, 0L);
    jg_load_level_resources(1);
    jg_initialize_monkeys();
    jg_initialize_twigs();
    jg_initialize_vines();
    jg_initialize_hippos();
    jg_initialize_bird();
    jg_initialize_snakes();
    jg_initialize_treasures();
    jg_begin_attempt(1);
    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    fade_palette_to_black();
    jg_level_finished = 0;
    SetRast(screen_rast_port, 0L);
    DRAW_BACKGROUND();
    jg_initialize_platform_map(1);
    free_scene_sample_set();
    request_disk(2);
    load_scene_sample_set(8);
    play_sound(92);
    jg_tile_has_diamond[jg_tile_map[jg_player_column][jg_player_row]] = 0;
    jg_ticks_since_bird = 0;
    clear_input_direction_and_fire_state();
    while (jg_level_finished == 0) {
        if (jg_full_redraw_countdown == 0) {
            jg_prepare_player_redraw();
        }
        jg_player_state_is_new = 0;
        jg_handle_player_input();
        jg_collect_tile_reward_and_check_fall();
        if (jg_level_finished != 0)
            continue;
        if (jg_player_state == LOST) {
            play_sound(NO_SOUND);
            Delay(50L);
            fade_palette_to_black();
            if (jg_attempt_number < 3) {
                jg_full_redraw_countdown = 3;
                is_dark = 1;
                jg_reset_camera_scroll();
                jg_load_level_resources(0);
                jg_begin_attempt(0);
                jg_initialize_monkeys();
                jg_initialize_platform_map(0);
                jg_initialize_hippos();
                jg_initialize_bird();
                Delay(100L);
                jg_ticks_since_bird = 0;
                play_sound(92);
            } else {
                break;
            }
        }
        jg_update_camera_scroll();
        if (jg_camera_is_scrolling) {
            jg_full_redraw_countdown = 3;
        }

        /* Everything in the three or four parts on the screen moves, then is drawn. */
        first = jg_camera_x / PART_WIDTH;
        end = (jg_camera_is_scrolling ? 4 : 3) + first;
        for (i = first; i < end; i++) {
            part = &jg_screen_parts[i];
            if (part->platform) {
                jg_update_player_platform_attachment(part->platform);
            }
            if (part->twig) {
                jg_update_twig(part->twig);
            }
            if (part->vine) {
                jg_swing_vine(part->vine);
                if (part->second_vine) {
                    jg_swing_vine(part->second_vine);
                }
            }
            if (part->monkey) {
                jg_update_monkey(part->monkey);
            }
            if (part->monkey) {
                jg_move_coconut(part->monkey);
            }
            if (part->snake) {
                jg_update_snake(part->snake);
                jg_check_snake_bite(part->snake);
            }
            if (part->treasure) {
                jg_check_treasure_reached(part->treasure);
            }
        }
        jg_update_hippos();
        jg_update_bird();
        jg_update_player_attachment();
        jg_update_player_state();
        if (jg_full_redraw_countdown > 1) {
            jg_clear_background_restore_queue();
        }
        if (jg_full_redraw_countdown > 0) {
            jg_redraw_scrolled_scene_region(jg_camera_x, 0, 320, jg_full_redraw_countdown == 1);
            jg_full_redraw_countdown--;
        } else {
            jg_restore_background_rectangles();
        }
        for (i = first; i < end; i++) {
            part = &jg_screen_parts[i];
            if (part->platform) {
                jg_draw_platform(part->platform);
            }
            if (part->monkey) {
                jg_draw_monkey(part->monkey);
            }
        }
        jg_draw_hippos();
        for (i = first; i < end; i++) {
            part = &jg_screen_parts[i];
            if (part->twig) {
                jg_draw_twig(part->twig);
            }
            if (part->monkey) {
                jg_draw_coconut(part->monkey);
                jg_check_coconut_hit(part->monkey);
            }
            if (part->vine) {
                jg_draw_vine(part->vine);
                if (part->second_vine) {
                    jg_draw_vine(part->second_vine);
                }
            }
            if (part->snake && jg_player_state == BITTEN) {
                jg_draw_snake(part->snake);
            }
            if (part->treasure) {
                jg_draw_treasure(part->treasure);
            }
        }
        jg_update_player_world_position();
        jg_draw_bird();
        jg_draw_status_bar();
        if (is_dark) {
            fade_palette_to_black();
            switch_display_buffer();
            palette_fade_target = jungle_scene_palette;
            fade_palette_to_target(jungle_scene_palette);
            is_dark = 0;
            clear_input_direction_and_fire_state();
        } else {
            switch_display_buffer();
        }
    }
    jg_release_loaded_resources();
    jg_free_scrolling_bitmap();
    fade_palette_to_black();
    Close(arc_file);
    arc_file = jg_saved_arc_file;
    arc_read_index(arc_file);
    play_sound(NO_SOUND);
    free_scene_sample_set();
    return jg_level_finished;
}

jg_release_loaded_resources()
{
    free_archive_bitmap(jg_splash_sprite);
    free_archive_bitmap(jg_nephew_narrow_sprite);
    free_archive_bitmap(jg_nephew_wide_sprite);
    free_archive_bitmap(jg_nephew_action_sprite);
    free_archive_bitmap(jg_foliage_sprite);
    free_archive_bitmap(jg_platform_sprite);
    free_archive_bitmap(jg_hippo_sprite);
    free_archive_bitmap(jg_monkey_sprite);
    free_archive_bitmap(jg_twig_sprite);
    free_archive_bitmap(jg_snake_sprite);
    free_archive_bitmap(jg_coconut_sprite);
    free_archive_bitmap(jg_treasure_sprite);
    free_archive_bitmap(jg_water_effect_sprite);
    free_archive_bitmap(jg_life_cap_sprite);
    free_archive_bitmap(jg_day_calendar_sprite);
    free_archive_bitmap(jg_money_panel_sprite);
    free_archive_bitmap(jg_bird_sprite);
    free_archive_bitmap(jg_diamond_sprite);
}

/* The camera follows in jumps: past 240 or before 72 pixels of the screen it scrolls to the next stop, 8
 * pixels a pass. */
jg_update_camera_scroll()
{
    if (jg_camera_is_scrolling) {
        if (jg_camera_goes_right == 1) {
            jg_camera_x += 8;
            if (jg_camera_x >= jg_camera_target_x) {
                jg_camera_x = jg_camera_target_x;
                jg_camera_is_scrolling = 0;
                jg_camera_arrived = 1;
            }
        } else {
            jg_camera_x -= 8;
            if (jg_camera_x <= jg_camera_target_x) {
                jg_camera_x = jg_camera_target_x;
                jg_camera_is_scrolling = 0;
                jg_camera_arrived = 1;
            }
        }
    } else if (jg_player_x >= jg_camera_x + 240 && jg_camera_x < 856) {
        jg_camera_is_scrolling = 1;
        jg_camera_target_x = jg_camera_stops[jg_player_x / PART_WIDTH - 1];
        jg_camera_goes_right = 1;
    } else if (jg_player_x < jg_camera_x + 72 && jg_player_state != HANG && jg_player_state != SPLASH &&
               jg_camera_x > 0) {
        jg_camera_is_scrolling = 1;
        jg_camera_target_x = jg_camera_stops[jg_player_x / PART_WIDTH - 1];
        jg_camera_goes_right = 0;
    }
}

/* Turns one key into the next state. Only a standing or hanging player obeys. */
void jg_handle_player_input()
{
    unsigned int action;
    int unused_row;
    int changed_vine;
    int old_state;
    int old_direction;
    struct Tile *platform;

    changed_vine = 0;
    old_state = jg_player_state;
    old_direction = jg_player_faces_right;
    platform = &jg_tiles[jg_ridden_platform];
    action = poll_controller_and_keyboard_input();
    jg_input_action = action;

    if (action & FIRE)
        action |= FIRE;
    if (jg_vine_pause > 0) {
        --jg_vine_pause;
        return;
    }

    if (jg_player_state == STAND) {
        switch (action) {
        case RIGHT:
            jg_player_state = WALK;
            if (jg_player_faces_right == 0)
                jg_player_faces_right = 1;
            if (PLAYER_MIDDLE_X + 20 > jg_get_grid_row_right_boundary(0, jg_player_column)) {
                if (jg_player_on_platform) {
                    jg_player_y = platform->row * 32 + 16;
                    jg_release_player_from_platform(jg_ridden_platform);
                } else if (!jg_player_on_hippo && !jg_tile_map[jg_player_column + 1][jg_player_row]) {
                    if (jg_find_adjacent_occupied_cell(1, 3, &unused_row) ||
                        (jg_player_row == 2 &&
                         jg_find_hippo_at((8 >> jg_player_faces_right) + jg_player_x + 16) > 0))
                        jg_player_state = LEAP;
                }
            }
            break;

        case LEFT:
            if (jg_player_x - 16 <= 0) {
                jg_player_state = STAND;
                break;
            } else {
                jg_player_state = WALK;
                if (jg_player_faces_right == 1)
                    jg_player_faces_right = 0;
                if (PLAYER_MIDDLE_X - 18 < jg_get_grid_row_left_boundary(0, jg_player_column)) {
                    if (jg_player_on_platform && jg_tile_map[jg_player_column + 1][platform->row]) {
                        jg_player_y = platform->row * 32 + 16;
                        jg_release_player_from_platform(jg_ridden_platform);
                    } else if (!jg_player_on_hippo && !jg_tile_map[jg_player_column - 1][jg_player_row]) {
                        if (jg_find_adjacent_occupied_cell(0, 3, &unused_row) ||
                            (jg_player_row == 2 &&
                             jg_find_hippo_at((8 >> jg_player_faces_right) + jg_player_x - 16) > 0))
                            jg_player_state = LEAP;
                    }
                }
            }
            break;

        case FIRE:
            jg_player_state = JUMP;
            break;

        case UP:
            if (jg_player_on_platform && jg_player_faces_right == 1) {
                jg_player_state = JUMP_OFF;
            } else if (jg_find_adjacent_occupied_cell(2, 2, &unused_row)) {
                if (jg_player_on_hippo) {
                    jg_player_on_hippo = 0;
                    jg_player_y = 130;
                    jg_player_row = (jg_player_y - 16) >> 5;
                    jg_player_state = CLIMB_FROM_HIPPO;
                } else
                    jg_player_state = CLIMB_UP;
            } else {
                if (jg_vine_in_column[jg_player_column]) {
                    if (jg_player_on_hippo) {
                        jg_player_state = REACH_UP;
                    } else if (jg_player_faces_right == 1 && jg_vine_in_column[jg_player_column + 1]) {
                        jg_player_state = REACH_RIGHT;
                    } else if (jg_player_faces_right == 0 && jg_vine_in_column[jg_player_column - 1]) {
                        jg_player_state = REACH_LEFT;
                    } else {
                        jg_player_state = REACH_UP;
                    }
                } else {
                    jg_player_state = REACH_UP;
                }
            }
            break;

        case DOWN:
            if (jg_player_on_hippo)
                jg_player_state = DUCK;
            else if (PLAYER_FEET_ROW >= 2) {
                if (jg_player_on_platform) {
                    jg_player_y = platform->row * 32 + 16;
                    jg_release_player_from_platform(jg_ridden_platform);
                }
                jg_player_state = CLIMB_TO_RIVER;
            } else
                jg_player_state = CLIMB_DOWN;
            break;

        default:
            ++jg_ticks_since_bird;
            break;
        }
    } else if (jg_player_state == HANG) {
        jg_vine_pause = 2;
        switch (action) {
        case DOWN:
            ++jg_player_row;
            jg_player_y = jg_player_row * 32 + 16;
            jg_held_vine = 0;
            if (jg_player_y + 16 > 112)
                jg_player_state = FALL;
            else
                jg_player_state = STAND;
            break;

        case RIGHT:
            if (jg_is_near_vine_end(jg_held_vine + 1, PLAYER_MIDDLE_X, jg_player_y + 16, 256)) {
                ++jg_held_vine;
                changed_vine = 1;
            } else {
                ++jg_player_row;
                jg_player_y = jg_player_row * 32 + 16;
                if (jg_player_y + 16 > 112)
                    jg_player_state = FALL;
                else
                    jg_player_state = STAND;
                jg_held_vine = 0;
            }
            break;

        case LEFT:
            if (jg_is_near_vine_end(jg_held_vine - 1, PLAYER_MIDDLE_X, jg_player_y + 16, 256)) {
                --jg_held_vine;
                changed_vine = 1;
            } else {
                ++jg_player_row;
                jg_player_y = jg_player_row * 32 + 16;
                jg_held_vine = 0;
                if (jg_player_y + 16 > 112)
                    jg_player_state = FALL;
                else
                    jg_player_state = STAND;
            }
            break;

        default:
            jg_vine_pause = 0;
            break;
        }
    }

    if (!changed_vine && (jg_player_state != old_state || jg_player_faces_right != old_direction))
        jg_select_player_animation(jg_player_state);
    FIND_PLAYER_ON_MAP();
    clear_input_direction_and_fire_state();
}

jg_update_player_attachment()
{
    if (jg_player_on_platform) {
        jg_follow_moving_platform(jg_ridden_platform, &jg_player_y);
    } else if (jg_player_on_hippo) {
        if (jg_hippo_is_under_water(jg_ridden_hippo)) {
            jg_player_state = FALL;
            jg_select_player_animation(FALL);
            jg_player_on_hippo = 0;
        } else {
            jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
            jg_redraw_hippo(jg_ridden_hippo, OF_PLAYER);
        }
    }
}

/* A diamond is worth 50 dollars. Without a branch, a neighbour branch in reach or a platform the player
 * falls. */
jg_collect_tile_reward_and_check_fall()
{
    int tile, left, middle, bottom;

    middle = PLAYER_MIDDLE_X;
    if (PLAYER_FEET_ROW < 3) {
        if ((tile = jg_tile_map[jg_player_column][PLAYER_FEET_ROW]) != 0 && jg_tile_has_diamond[tile] != 0) {
            left = jg_player_column * COLUMN_WIDTH;
            bottom = (PLAYER_FEET_ROW << 5) + 48;
            if (integer_within_inclusive_range(left + 15, middle, left + 33) &&
                integer_within_inclusive_range(bottom - 15, jg_player_y + 18, bottom)) {
                play_sound(32);
                jg_tile_has_diamond[tile] = 0;
                total_money += 50;
                jg_full_redraw_countdown = 3;
            }
        }
    }

    switch (jg_player_state) {
    case WALK:
    case STAND:
        do {
            if (jg_player_on_platform != 0) {
                break;
            }
            if (jg_tile_map[jg_player_column][PLAYER_FEET_ROW] == 0 && jg_player_row < 3) {
                if (jg_tile_map[jg_player_column - 1][PLAYER_FEET_ROW] != 0 &&
                    middle + 1 < jg_get_grid_row_right_boundary(0, jg_player_column - 1)) {
                    break;
                }
                if (jg_tile_map[jg_player_column + 1][PLAYER_FEET_ROW] != 0 &&
                    middle + 4 > jg_get_grid_row_left_boundary(0, jg_player_column + 1)) {
                    break;
                }
                jg_player_state = FALL;
                jg_select_player_animation(FALL);
            }
        } while (0);
        break;
    }
}

/* The player's state after its animation moved on: where a jump, a climb or a fall ends. */
jg_update_player_state()
{
    int top_x;
    int top_y;
    int hippo;
    int found;
    int done;
    int old_state;
    int is_at_end;
    char *unused;

    done = 0;
    old_state = jg_player_state;
    is_at_end = (jg_player_step_index + 1 >= jg_player_step_last);
    unused = (char *)jg_tiles + ((long)jg_ridden_platform * 52);
    if (jg_player_state_is_new > 0)
        return;
    FIND_PLAYER_ON_MAP();

    switch (jg_player_state) {
    case REACH_UP:
        if (is_at_end) {
            jg_player_y += 8;
            jg_player_state = STAND;
        }
        break;
    case JUMP:
        if (is_at_end) {
            jg_player_state = STAND;
            jg_player_x += jg_player_faces_right == 0 ? 14 : -14;
        }
        break;
    case REACH_RIGHT:
        if (is_at_end) {
            if ((found = jg_vine_in_column[jg_player_column]) != 0 &&
                jg_is_near_vine_end(found, jg_player_x + 15, jg_player_y + 24, 324)) {
                jg_held_vine = found;
                jg_player_state = HANG;
            } else {
                jg_player_state = FALL;
            }
        }
        break;
    case REACH_LEFT:
        if (is_at_end) {
            if ((found = jg_vine_in_column[jg_player_column]) != 0 &&
                jg_is_near_vine_end(found, jg_player_x + 4, jg_player_y + 8, 324)) {
                jg_held_vine = found;
                jg_player_state = HANG;
            } else {
                jg_player_state = FALL;
            }
        }
        break;
    case KNOCKED:
        if (is_at_end)
            jg_player_state = FALL;
        break;
    case CLIMB_FROM_HIPPO:
        if (is_at_end) {
            jg_player_y = ((jg_player_y >> 5) << 5) + 16;
            jg_player_state = STAND;
        }
        break;
    case CLIMB_UP:
        if (is_at_end) {
            jg_player_y += 7;
            jg_player_state = STAND;
        }
        break;
    case CLIMB_DOWN:
        if (is_at_end) {
            jg_player_y += 6;
            jg_player_state = STAND;
        } else if (jg_player_step_index == 5) {
            if (jg_tile_map[jg_player_column][jg_player_row + 1] == 0)
                jg_player_state = FALL;
        }
        break;
    case CLIMB_TO_RIVER:
        if (is_at_end) {
            jg_player_y += 5;
            if ((hippo = jg_find_hippo_at(jg_player_x)) >= 0) {
                jg_ridden_hippo = hippo;
                jg_board_hippo(jg_ridden_hippo);
                jg_player_on_hippo = 1;
                jg_player_state = STAND;
                jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
                jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
            } else {
                jg_player_state = FALL;
            }
        }
        break;
    case DUCK:
        if (is_at_end)
            jg_player_state = STAND;
        break;
    case JUMP_OFF:
        if (jg_player_step_index == 1) {
            jg_release_player_from_platform(jg_ridden_platform);
        } else if (jg_player_step_index == 6) {
            found = jg_tile_map[jg_player_column][(jg_player_y + 14) >> 5];
            if (found == 0 || (jg_player_on_platform && found == jg_ridden_platform)) {
                jg_player_state = FALL;
                break;
            }
        } else if (is_at_end) {
            jg_player_y = (PLAYER_FEET_ROW << 5) + 16;
            jg_player_state = STAND;
            play_sound(119);
        }
        if ((found = jg_vine_in_column[jg_player_column]) != 0 &&
            jg_is_near_vine_end(found, PLAYER_MIDDLE_X, jg_player_y + 16, 1024)) {
            jg_held_vine = found;
            jg_player_state = HANG;
        }
        break;
    case LEAP:
        if (jg_player_step_index == 4 && PLAYER_FEET_ROW > 2) {
            jg_player_y += 8;
        } else if (is_at_end) {
            if (jg_player_row >= 3) {
                if ((hippo = jg_find_hippo_at(PLAYER_MIDDLE_X)) >= 0) {
                    jg_ridden_hippo = hippo;
                    jg_board_hippo(jg_ridden_hippo);
                    jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
                    jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
                    jg_player_on_hippo = 1;
                } else {
                    jg_player_state = SPLASH;
                }
            }
            jg_player_state = STAND;
            play_sound(119);
        }
        break;
    case WALK:
        if (is_at_end) {
            play_sound(10);
            LEFT_FOOT ^= 1;
            jg_player_state = STAND;
        }
        break;
    case FALL:
        if (jg_player_y + 40 >= 154) {
            if ((hippo = jg_find_hippo_at(PLAYER_MIDDLE_X)) >= 0) {
                jg_ridden_hippo = hippo;
                jg_board_hippo(jg_ridden_hippo);
                jg_player_on_hippo = 1;
                jg_player_state = STAND;
                jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
                jg_ride_hippo(jg_ridden_hippo, &jg_player_x, &jg_player_y);
            } else {
                jg_player_state = SPLASH;
            }
        } else {
            jg_player_y += 16;
            done = 1;
        }
        break;
    case HANG:
        jg_get_vine_ends(jg_held_vine, &top_x, &top_y, &jg_player_x, &jg_player_y);
        if (jg_player_x < top_x) {
            jg_player_sprite->frame = jg_player_faces_right == 1 ? 28 : 30;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 20;
                jg_player_y -= 13;
            } else {
                jg_player_x -= 9;
                jg_player_y -= 12;
            }
        } else if (jg_player_x > top_x) {
            jg_player_sprite->frame = jg_player_faces_right == 1 ? 29 : 31;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 6;
                jg_player_y -= 12;
            } else {
                jg_player_x += 4;
                jg_player_y -= 10;
            }
        } else {
            jg_player_sprite->frame = jg_player_faces_right == 1 ? 23 : 27;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 12;
                jg_player_y -= 1;
            } else {
                jg_player_x -= 5;
                jg_player_y += 0;
            }
        }
        done = 1;
        break;
    case SPLASH:
        if (is_at_end)
            jg_player_state = LOST;
        break;
    default:
        done = 1;
        break;
    }

    if (!done) {
        if (old_state != jg_player_state)
            jg_select_player_animation(jg_player_state);
        else
            jg_advance_player_animation();
    }
    FIND_PLAYER_ON_MAP();
}

/* Draws the player and keeps where he was for the two passes until his place is restored. */
jg_update_player_world_position()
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
    if (jg_player_state != BITTEN)
        draw_masked_sprite(jg_player_sprite);
}

jg_prepare_player_redraw()
{
    if (jg_player_erase_sprite == jg_nephew_narrow_sprite ||
        jg_player_erase_sprite == jg_nephew_action_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 40, 33, 22);
        jg_redraw_tiles_in_rectangle(jg_player_erase_x, jg_player_erase_y, 40, 33, OF_PLAYER);
    } else if (jg_player_erase_sprite == jg_nephew_wide_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 48, 41, 22);
        jg_redraw_tiles_in_rectangle(jg_player_erase_x, jg_player_erase_y, 48, 41, OF_PLAYER);
    } else if (jg_player_erase_sprite == jg_splash_sprite) {
        jg_queue_background_restore_rectangle(jg_player_erase_x, jg_player_erase_y, 88, 34, 22);
        jg_redraw_tiles_in_rectangle(jg_player_erase_x, jg_player_erase_y, 88, 34, OF_PLAYER);
    }
}

/* Each attempt is another nephew: the four colours of his clothes change. He starts on the first
 * branch. */
jg_begin_attempt(is_first)
int is_first;
{
    int attempts_left;

    if (is_first)
        jg_attempt_number = 1;
    else
        jg_attempt_number++;
    attempts_left = 3 - jg_attempt_number + 1;
    switch (attempts_left) {
    case 3:
        jg_nephew_colours[0] = 0x062;
        jg_nephew_colours[1] = 0x082;
        jg_nephew_colours[2] = 0x0b3;
        jg_nephew_colours[3] = 0x4d8;
        break;
    case 2:
        jg_nephew_colours[0] = 0x005;
        jg_nephew_colours[1] = 0x008;
        jg_nephew_colours[2] = 0x11c;
        jg_nephew_colours[3] = 0x44d;
        break;
    case 1:
        jg_nephew_colours[0] = 0x500;
        jg_nephew_colours[1] = 0x800;
        jg_nephew_colours[2] = 0xc00;
        jg_nephew_colours[3] = 0xd44;
        break;
    }
    copy_palette_to_copper_lists(0);
    jg_player_state = STAND;
    jg_player_faces_right = 1;
    jg_player_steps_with_left_foot = 0;
    jg_player_on_hippo = 0;
    jg_player_on_platform = 0;
    jg_ridden_hippo = 0;
    jg_ridden_platform = 0;
    jg_held_vine = 0;
    jg_find_initial_occupied_cell(&jg_player_column, &jg_player_row);
    jg_player_x = jg_player_column * COLUMN_WIDTH + 8;
    jg_player_y = (jg_player_row << 5) + 16;
    jg_player_erase_x = jg_player_previous_x = jg_player_x - (jg_player_faces_right ? 16 : 0);
    jg_player_previous_y = jg_player_y;
    jg_player_erase_y = jg_player_y;
    jg_select_player_animation(jg_player_state);
}

/* Loads the level, once. The steps of the player's and the platforms' animations are written out here. */
jg_load_level_resources(is_first)
int is_first;
{
    int i;

    jg_camera_x = 0;
    jg_unused_8a40 = 0;
    jg_camera_is_scrolling = 0;
    jg_full_redraw_countdown = 3;
    jg_level_finished = 0;
    if (is_first) {
        jg_saved_arc_file = arc_file;
        request_disk(2);
        arc_file = Open("DT2:jg.arc", 1005L);
        arc_read_index(arc_file);
        if (jg_level_number == 0)
            jg_level_record = LoadIT(1, 0L);
        else if (jg_level_number == 1)
            jg_level_record = LoadIT(2, 0L);
        else
            jg_level_record = LoadIT(3, 0L);
        jg_level_text_length = jg_level_record->length;
        if (jg_level_text_length > 4000)
            report_loader_error(2212);
        for (i = 0; i < jg_level_text_length; i++)
            jg_level_text[i] = jg_level_record->text[i];
        free_text_block(jg_level_record);
        jg_parse_screen_parts(jg_level_text);
        jg_parse_grid_and_platform_sections(jg_level_text);
        jg_parse_twigs(jg_level_text);
        jg_parse_snakes(jg_level_text);
        jg_parse_vines(jg_level_text);
        jg_parse_monkeys(jg_level_text);
        jg_parse_treasures(jg_level_text);
        jg_parse_hippos(jg_level_text);
        LoadIT(4, archive_image_bitmap);
        jg_tree_bitmap = LoadIT(7, 0L);
        jg_initialize_scrolling_scene();
        free_archive_bitmap(jg_tree_bitmap);
        jg_splash_sprite = LoadIT(0, 0L);
        jg_nephew_narrow_sprite = LoadIT(5, 0L);
        jg_nephew_wide_sprite = LoadIT(6, 0L);
        jg_nephew_action_sprite = LoadIT(17, 0L);
        jg_foliage_sprite = LoadIT(8, 0L);
        jg_platform_sprite = LoadIT(9, 0L);
        jg_monkey_sprite = LoadIT(11, 0L);
        jg_twig_sprite = LoadIT(12, 0L);
        jg_snake_sprite = LoadIT(13, 0L);
        jg_coconut_sprite = LoadIT(14, 0L);
        jg_hippo_sprite = LoadIT(10, 0L);
        jg_treasure_sprite = LoadIT(15, 0L);
        jg_water_effect_sprite = LoadIT(16, 0L);
        jg_bird_sprite = LoadIT(18, 0L);
        jg_diamond_sprite = LoadIT(19, 0L);
        jg_diamond_sprite->frame = 0;
        jg_life_cap_sprite = LoadIT(20, 0L);
        jg_day_calendar_sprite = LoadIT(21, 0L);
        jg_money_panel_sprite = LoadIT(22, 0L);
        jg_day_calendar_sprite->x = 8;
        jg_day_calendar_sprite->y = 178;
        jg_day_calendar_sprite->frame = 0;
        jg_money_panel_sprite->x = 40;
        jg_money_panel_sprite->y = 177;
        jg_money_panel_sprite->frame = 0;
        for (i = 0; i < 5; i++) {
            jg_stand_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_stand_steps[0].frame = 20;
        jg_stand_steps[1].frame = 24;
        for (i = 0; i < 10; i++) {
            jg_walk_right_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_walk_right_steps[0].sprite = jg_nephew_narrow_sprite;
        jg_walk_right_steps[0].frame = 0;
        jg_walk_right_steps[0].x = 16;
        jg_walk_right_steps[1].frame = 1;
        jg_walk_right_steps[2].frame = 2;
        jg_walk_right_steps[3].frame = 3;
        jg_walk_right_steps[4].frame = 4;
        jg_walk_right_steps[5].frame = 5;
        jg_walk_right_steps[5].x = 16;
        jg_walk_right_steps[6].frame = 6;
        jg_walk_right_steps[7].frame = 7;
        jg_walk_right_steps[8].frame = 8;
        jg_walk_right_steps[9].frame = 9;
        for (i = 0; i < 10; i++) {
            jg_walk_left_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_walk_left_steps[0].sprite = jg_nephew_narrow_sprite;
        jg_walk_left_steps[0].frame = 10;
        jg_walk_left_steps[0].x = -16;
        jg_walk_left_steps[1].frame = 11;
        jg_walk_left_steps[2].frame = 12;
        jg_walk_left_steps[3].frame = 13;
        jg_walk_left_steps[4].frame = 14;
        jg_walk_left_steps[5].frame = 15;
        jg_walk_left_steps[5].x = -16;
        jg_walk_left_steps[6].frame = 16;
        jg_walk_left_steps[7].frame = 17;
        jg_walk_left_steps[8].frame = 18;
        jg_walk_left_steps[9].frame = 19;
        for (i = 0; i < 8; i++) {
            jg_leap_right_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_leap_right_steps[0].frame = 21;
        jg_leap_right_steps[0].x = 10;
        jg_leap_right_steps[0].y = 0;
        jg_leap_right_steps[1].frame = 20;
        jg_leap_right_steps[1].x = 2;
        jg_leap_right_steps[1].y = -12;
        jg_leap_right_steps[2].frame = 7;
        jg_leap_right_steps[2].x = 2;
        jg_leap_right_steps[2].y = 12;
        jg_leap_right_steps[2].sprite = jg_nephew_action_sprite;
        jg_leap_right_steps[3].frame = 7;
        jg_leap_right_steps[3].x = 2;
        jg_leap_right_steps[3].y = 8;
        jg_leap_right_steps[3].sprite = jg_nephew_action_sprite;
        jg_leap_right_steps[4].frame = 7;
        jg_leap_right_steps[4].x = 2;
        jg_leap_right_steps[4].y = 10;
        jg_leap_right_steps[4].sprite = jg_nephew_action_sprite;
        jg_leap_right_steps[5].frame = 7;
        jg_leap_right_steps[5].x = 2;
        jg_leap_right_steps[5].y = 14;
        jg_leap_right_steps[5].sprite = jg_nephew_action_sprite;
        jg_leap_right_steps[6].frame = 21;
        jg_leap_right_steps[6].x = 10;
        jg_leap_right_steps[6].y = 0;
        jg_leap_right_steps[7].frame = 20;
        jg_leap_right_steps[7].x = -10;
        jg_leap_right_steps[7].y = 0;
        for (i = 0; i < 8; i++) {
            jg_leap_left_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_leap_left_steps[0].frame = 25;
        jg_leap_left_steps[0].x = -10;
        jg_leap_left_steps[0].y = 0;
        jg_leap_left_steps[1].frame = 24;
        jg_leap_left_steps[1].x = -2;
        jg_leap_left_steps[1].y = -12;
        jg_leap_left_steps[2].frame = 3;
        jg_leap_left_steps[2].x = -2;
        jg_leap_left_steps[2].y = 12;
        jg_leap_left_steps[2].sprite = jg_nephew_action_sprite;
        jg_leap_left_steps[3].frame = 3;
        jg_leap_left_steps[3].x = -2;
        jg_leap_left_steps[3].y = 8;
        jg_leap_left_steps[3].sprite = jg_nephew_action_sprite;
        jg_leap_left_steps[4].frame = 3;
        jg_leap_left_steps[4].x = -2;
        jg_leap_left_steps[4].y = 10;
        jg_leap_left_steps[4].sprite = jg_nephew_action_sprite;
        jg_leap_left_steps[5].frame = 3;
        jg_leap_left_steps[5].x = -2;
        jg_leap_left_steps[5].y = 14;
        jg_leap_left_steps[5].sprite = jg_nephew_action_sprite;
        jg_leap_left_steps[6].frame = 25;
        jg_leap_left_steps[6].x = -10;
        jg_leap_left_steps[6].y = 0;
        jg_leap_left_steps[7].frame = 24;
        jg_leap_left_steps[7].x = 10;
        jg_leap_left_steps[7].y = 0;
        for (i = 0; i < 3; i++) {
            jg_duck_right_steps[i].sprite = jg_nephew_narrow_sprite;
            jg_duck_left_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_duck_right_steps[0].frame = 21;
        jg_duck_right_steps[0].x = 16;
        jg_duck_right_steps[1].frame = 22;
        jg_duck_right_steps[1].x = 0;
        jg_duck_right_steps[1].duration = 7;
        jg_duck_right_steps[2].frame = 20;
        jg_duck_right_steps[2].x = -16;
        jg_duck_left_steps[0].frame = 25;
        jg_duck_left_steps[0].x = -16;
        jg_duck_left_steps[1].frame = 26;
        jg_duck_left_steps[1].x = 0;
        jg_duck_left_steps[1].duration = 7;
        jg_duck_left_steps[2].frame = 24;
        jg_duck_left_steps[2].x = 16;
        for (i = 0; i < 7; i++) {
            jg_climb_from_hippo_steps[i].sprite = jg_nephew_wide_sprite;
        }
        jg_climb_from_hippo_steps[0].frame = 4;
        jg_climb_from_hippo_steps[0].y = -8;
        jg_climb_from_hippo_steps[1].frame = 5;
        jg_climb_from_hippo_steps[1].y = -12;
        jg_climb_from_hippo_steps[2].frame = 6;
        jg_climb_from_hippo_steps[2].y = -8;
        jg_climb_from_hippo_steps[3].frame = 7;
        jg_climb_from_hippo_steps[3].y = -6;
        jg_climb_from_hippo_steps[4].frame = 8;
        jg_climb_from_hippo_steps[4].y = 0;
        jg_climb_from_hippo_steps[5].frame = 7;
        jg_climb_from_hippo_steps[5].y = 0;
        jg_climb_from_hippo_steps[6].frame = 4;
        jg_climb_from_hippo_steps[6].y = -21;
        for (i = 0; i < 7; i++) {
            jg_climb_to_river_steps[i].sprite = jg_nephew_wide_sprite;
        }
        jg_climb_to_river_steps[0].frame = 4;
        jg_climb_to_river_steps[0].y = 3;
        jg_climb_to_river_steps[1].frame = 7;
        jg_climb_to_river_steps[1].y = 14;
        jg_climb_to_river_steps[2].frame = 8;
        jg_climb_to_river_steps[2].y = 0;
        jg_climb_to_river_steps[3].frame = 7;
        jg_climb_to_river_steps[3].y = 0;
        jg_climb_to_river_steps[4].frame = 6;
        jg_climb_to_river_steps[4].y = 6;
        jg_climb_to_river_steps[5].frame = 5;
        jg_climb_to_river_steps[5].y = 10;
        jg_climb_to_river_steps[6].frame = 4;
        jg_climb_to_river_steps[6].y = 6;
        for (i = 0; i < 7; i++) {
            jg_climb_up_steps[i].sprite = jg_nephew_wide_sprite;
        }
        jg_climb_up_steps[0].frame = 4;
        jg_climb_up_steps[0].y = -7;
        jg_climb_up_steps[1].frame = 5;
        jg_climb_up_steps[1].y = 3;
        jg_climb_up_steps[2].frame = 6;
        jg_climb_up_steps[2].y = -7;
        jg_climb_up_steps[3].frame = 7;
        jg_climb_up_steps[3].y = -6;
        jg_climb_up_steps[4].frame = 8;
        jg_climb_up_steps[4].y = 0;
        jg_climb_up_steps[5].frame = 7;
        jg_climb_up_steps[5].y = 0;
        jg_climb_up_steps[6].frame = 4;
        jg_climb_up_steps[6].y = -22;
        for (i = 0; i < 7; i++) {
            jg_climb_down_steps[i].sprite = jg_nephew_wide_sprite;
        }
        jg_climb_down_steps[0].frame = 4;
        jg_climb_down_steps[0].y = -7;
        jg_climb_down_steps[1].frame = 7;
        jg_climb_down_steps[1].y = 23;
        jg_climb_down_steps[2].frame = 8;
        jg_climb_down_steps[2].y = 0;
        jg_climb_down_steps[3].frame = 7;
        jg_climb_down_steps[3].y = 0;
        jg_climb_down_steps[4].frame = 6;
        jg_climb_down_steps[4].y = 6;
        jg_climb_down_steps[5].frame = 5;
        jg_climb_down_steps[5].y = 8;
        jg_climb_down_steps[6].frame = 4;
        jg_climb_down_steps[6].y = -4;
        for (i = 0; i < 9; i++) {
            jg_jump_off_right_steps[i].sprite = jg_nephew_action_sprite;
        }
        jg_jump_off_right_steps[0].frame = 4;
        jg_jump_off_right_steps[1].frame = 5;
        jg_jump_off_right_steps[2].frame = 0;
        jg_jump_off_right_steps[2].sprite = jg_nephew_wide_sprite;
        jg_jump_off_right_steps[2].x = 5;
        jg_jump_off_right_steps[2].y = -14;
        jg_jump_off_right_steps[3].frame = 0;
        jg_jump_off_right_steps[3].sprite = jg_nephew_wide_sprite;
        jg_jump_off_right_steps[3].x = 5;
        jg_jump_off_right_steps[3].y = -12;
        jg_jump_off_right_steps[4].frame = 0;
        jg_jump_off_right_steps[4].sprite = jg_nephew_wide_sprite;
        jg_jump_off_right_steps[4].x = 5;
        jg_jump_off_right_steps[4].y = -10;
        jg_jump_off_right_steps[5].frame = 7;
        jg_jump_off_right_steps[5].x = 5;
        jg_jump_off_right_steps[5].y = -8;
        jg_jump_off_right_steps[6].frame = 7;
        jg_jump_off_right_steps[6].x = 5;
        jg_jump_off_right_steps[6].y = 2;
        jg_jump_off_right_steps[7].frame = 6;
        jg_jump_off_right_steps[7].x = 13;
        jg_jump_off_right_steps[7].y = 3;
        jg_jump_off_right_steps[8].frame = 20;
        jg_jump_off_right_steps[8].sprite = jg_nephew_narrow_sprite;
        jg_jump_off_right_steps[8].x = -10;
        jg_jump_off_right_steps[8].y = 4;
        jg_knocked_steps[0].sprite = jg_nephew_wide_sprite;
        jg_knocked_steps[0].frame = 9;
        jg_knocked_steps[0].duration = 5;
        jg_reach_right_steps[0].sprite = jg_nephew_action_sprite;
        jg_reach_right_steps[0].frame = 5;
        jg_reach_right_steps[1].sprite = jg_nephew_wide_sprite;
        jg_reach_right_steps[1].frame = 0;
        jg_reach_right_steps[1].x = 4;
        jg_reach_right_steps[1].y = -7;
        jg_reach_left_steps[0].sprite = jg_nephew_action_sprite;
        jg_reach_left_steps[0].frame = 1;
        jg_reach_left_steps[1].sprite = jg_nephew_wide_sprite;
        jg_reach_left_steps[1].frame = 2;
        jg_reach_left_steps[1].x = -4;
        jg_reach_left_steps[1].y = -7;
        for (i = 0; i < 5; i++) {
            jg_jump_right_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_jump_right_steps[0].frame = 21;
        jg_jump_right_steps[0].x = 14;
        jg_jump_right_steps[1].frame = 4;
        jg_jump_right_steps[1].x = -8;
        jg_jump_right_steps[1].sprite = jg_nephew_action_sprite;
        jg_jump_right_steps[2].frame = 7;
        jg_jump_right_steps[2].duration = 8;
        jg_jump_right_steps[2].y = -24;
        jg_jump_right_steps[2].x = -8;
        jg_jump_right_steps[2].sprite = jg_nephew_action_sprite;
        jg_jump_right_steps[3].frame = 4;
        jg_jump_right_steps[3].x = 8;
        jg_jump_right_steps[3].y = 24;
        jg_jump_right_steps[3].sprite = jg_nephew_action_sprite;
        jg_jump_right_steps[4].frame = 21;
        jg_jump_right_steps[4].x = 8;
        for (i = 0; i < 5; i++) {
            jg_jump_left_steps[i].sprite = jg_nephew_narrow_sprite;
        }
        jg_jump_left_steps[0].frame = 25;
        jg_jump_left_steps[0].x = -14;
        jg_jump_left_steps[1].frame = 0;
        jg_jump_left_steps[1].x = 8;
        jg_jump_left_steps[1].sprite = jg_nephew_action_sprite;
        jg_jump_left_steps[2].frame = 3;
        jg_jump_left_steps[2].duration = 8;
        jg_jump_left_steps[2].y = -24;
        jg_jump_left_steps[2].x = 6;
        jg_jump_left_steps[2].sprite = jg_nephew_action_sprite;
        jg_jump_left_steps[3].frame = 0;
        jg_jump_left_steps[3].x = -6;
        jg_jump_left_steps[3].y = 24;
        jg_jump_left_steps[3].sprite = jg_nephew_action_sprite;
        jg_jump_left_steps[4].frame = 25;
        jg_jump_left_steps[4].x = -8;
        for (i = 0; i < 3; i++) {
            jg_reach_up_steps[i].sprite = jg_nephew_wide_sprite;
        }
        jg_reach_up_steps[0].frame = 4;
        jg_reach_up_steps[0].y = -8;
        jg_reach_up_steps[1].frame = 5;
        jg_reach_up_steps[2].frame = 4;
        for (i = 0; i < 5; i++) {
            jg_splash_steps[i].sprite = jg_splash_sprite;
            jg_splash_steps[i].duration = 3;
        }
        jg_splash_steps[0].frame = 0;
        jg_splash_steps[0].x = -23;
        jg_splash_steps[1].frame = 1;
        jg_splash_steps[2].frame = 2;
        jg_splash_steps[3].frame = 3;
        jg_splash_steps[4].frame = 4;
        for (i = 0; i < 6; i++) {
            jg_platform_steps[i].sprite = jg_platform_sprite;
            jg_platform_steps[i].y = -6;
        }
        jg_platform_steps[0].frame = 0;
        jg_platform_steps[0].tilt = 0;
        jg_platform_steps[0].duration = 1;
        jg_platform_steps[1].frame = 1;
        jg_platform_steps[1].tilt = 10;
        jg_platform_steps[1].duration = 1;
        jg_platform_steps[2].frame = 2;
        jg_platform_steps[2].duration = 4;
        jg_platform_steps[2].tilt = 23;
        jg_platform_steps[3].frame = 1;
        jg_platform_steps[3].duration = 1;
        jg_platform_steps[3].tilt = 10;
        jg_platform_steps[4].frame = 0;
        jg_platform_steps[4].tilt = 0;
        jg_platform_steps[4].duration = 1;
        jg_platform_steps[5].frame = 3;
        jg_platform_steps[5].duration = 3;
        jg_platform_steps[5].tilt = -4;
    }
}

/* "C": the number of the level. */
jg_parse_level_number(text)
char *text;
{
    char *line;

    line = find_character(text, 'C');
    if (sscanf(line, "C %d", &jg_level_number) < 1)
        report_loader_error(44);
}

/* "L": what stands in each part of the world. */
jg_parse_screen_parts(text)
char *text;
{
    char *line;
    int rows;
    struct ScreenPart *part;

    line = find_character(text, 'L');
    if (sscanf(line, "L %d", &rows) < 1)
        report_loader_error(55);
    NEXT_LINE(line);
    for (part = jg_screen_parts; part - jg_screen_parts < rows; part++) {
        if (sscanf(line, "%*d %d %d %d %d %d %d %d\n",
                   &part->platform, &part->twig, &part->vine,
                   &part->second_vine, &part->snake, &part->monkey,
                   &part->treasure) != 7)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(67);
    next_row:
        ;
    }
}

/* The bird comes when the player stands still too long. */
jg_initialize_bird()
{
    int i;

    for (i = 0; i < 4; i++)
        jg_bird_steps[i].sprite = jg_bird_sprite;
    jg_bird_steps[0].frame = 0;
    jg_bird_steps[1].frame = 1;
    jg_bird_steps[2].frame = 2;
    jg_bird_steps[3].frame = 1;
    jg_bird_state = 0;
    jg_bird_x = 0;
    jg_bird_y = 0;
    switch (difficulty_level) {
    case 0:
        jg_bird_wait_ticks = 350;
        break;
    case 1:
        jg_bird_wait_ticks = 200;
        break;
    case 2:
        jg_bird_wait_ticks = 100;
        break;
    }
}

/* It flies in from the right at the height of the player and throws him off his branch. */
jg_update_bird()
{
    int x;
    int y;

    switch (jg_bird_state) {
    case 0:
        if (jg_ticks_since_bird > jg_bird_wait_ticks) {
            jg_bird_state = 1;
            jg_bird_x = jg_camera_x + 318;
            jg_bird_y = jg_player_y + 12;
            jg_bird_previous_x = jg_bird_x;
            jg_bird_previous_y = jg_bird_y;
            jg_bird_erase_x = jg_bird_previous_x;
            jg_bird_erase_y = jg_bird_previous_y;
            jg_redraw_bird(OF_BIRD);
            jg_start_animation_sequence(BIRD_ANIMATION, &jg_bird_animation, jg_bird_state, jg_bird_x,
                                        jg_bird_y);
        }
        break;

    case 1:
        x = PLAYER_MIDDLE_X;
        y = jg_player_y + 16;
        switch (jg_player_state) {
        case REACH_UP:
            y += 8;
            break;
        case SPLASH:
            x += 16;
            y += 8;
            break;
        }

        if (rectangles_intersect(x - 4, y - 6, x + 4, y + 6, jg_bird_x + 8, jg_bird_y + 8, jg_bird_x + 18,
                                 jg_bird_y + 20) &&
            jg_player_state != FALL && jg_player_state != BITTEN) {
            if (jg_player_on_hippo) {
                jg_sink_hippo(jg_ridden_hippo);
                jg_player_on_hippo = 0;
            }
            jg_player_state = FALL;
            jg_select_player_animation(FALL);
        }

        if (jg_bird_x + 32 < jg_camera_x) {
            jg_bird_state = 0;
            jg_ticks_since_bird = 0;
        } else {
            jg_bird_x -= 4;
            jg_advance_animation_sequence(BIRD_ANIMATION, &jg_bird_animation);
        }
        jg_redraw_bird(OF_BIRD);
        break;
    }
}

jg_draw_bird()
{
    if (jg_bird_state) {
        jg_bird_animation.x = jg_bird_x;
        jg_bird_animation.y = jg_bird_y;
        jg_draw_animation(&jg_bird_animation);
    }
    jg_bird_erase_x = jg_bird_previous_x;
    jg_bird_erase_y = jg_bird_previous_y;
    jg_bird_previous_x = jg_bird_x;
    jg_bird_previous_y = jg_bird_y;
}

jg_redraw_bird(who)
int who;
{
    jg_bird_animation.draws = 2;
    if (who == OF_BIRD)
        jg_queue_background_restore_rectangle(jg_bird_erase_x, jg_bird_erase_y, 40, 32, 33);
    jg_redraw_objects_in_region(OF_BIRD, jg_bird_erase_x, jg_bird_erase_y, 40, 32);
}

/* Everything in the parts a moving thing covered has to be drawn again. The callers pass y and a height
 * too: this function takes x and y as one long and uses only the x. */
jg_redraw_objects_in_region(who, place, width)
int who, width;
long place;
{
    struct ScreenPart *part, *last;

    if (X_OF(place) < 0)
        X_OF(place) = 0;
    part = &jg_screen_parts[X_OF(place) / PART_WIDTH];
    last = &jg_screen_parts[(X_OF(place) + width) / PART_WIDTH];
    for (; part <= last; part++) {
        if (part->platform)
            jg_redraw_platform(part->platform, who);
        if (part->twig)
            jg_redraw_twig(part->twig, who);
        if (part->monkey)
            jg_redraw_monkey(part->monkey, who);
        if (part->snake)
            jg_redraw_snake(part->snake, who);
        if (part->treasure)
            jg_redraw_treasure(part->treasure, who);
    }
}

long squared_distance_long(x1, y1, x2, y2)
int x1, y1, x2, y2;
{
    long dx, dy;

    dx = (x1 - x2 < 0) ? -(x1 - x2) : x1 - x2;
    dy = (y1 - y2 < 0) ? -(y1 - y2) : y1 - y2;
    return dx * dx + dy * dy;
}

integer_within_inclusive_range(low, value, high)
int low, value, high;
{
    return value >= low && value <= high;
}

point_inside_rectangle(left, top, x, y, right, bottom)
int left, top, x, y, right, bottom;
{
    return integer_within_inclusive_range(left, x, right) && integer_within_inclusive_range(top, y, bottom);
}

rectangles_intersect(left, top, right, bottom, other_left, other_top, other_right, other_bottom)
int left, top, right, bottom, other_left, other_top, other_right, other_bottom;
{
    return other_right >= left && other_left <= right && other_bottom >= top && other_top <= bottom;
}

draw_rectangle_outline(x, y, width, height, pen)
int x, y, width, height;
char pen;
{
    *screen_foreground_pen = pen;
    DRAW_LINE(x, y, x + width, y);
    DRAW_LINE(x, y + height, x + width, y + height);
    DRAW_LINE(x, y, x, y + height);
    DRAW_LINE(x + width, y, x + width, y + height);
}

/* Below the world: the day, the money and a cap for each attempt left. A splash reaches into it. */
void jg_draw_status_bar()
{
    char saved_pen;
    int i;
    int top;
    int is_touched;

    top = PLAY_HEIGHT;
    is_touched = 0;
    saved_pen = *screen_foreground_pen;
    if (jg_player_state == SPLASH || integer_within_inclusive_range(top, jg_player_y + 32, PLAY_HEIGHT))
        is_touched = 1;
    if (is_touched || jg_full_redraw_countdown) {
        *screen_foreground_pen = 0;
        SetAPen(screen_rast_port, (long)*screen_foreground_pen);
        RectFill(screen_rast_port, 0L, (long)top, 319L, 199L);
        *screen_foreground_pen = 17;
        DRAW_LINE(319, top, 319, 199);
        DRAW_LINE(0, 199, 319, 199);
        DRAW_LINE(0, top, 0, 199);
        draw_masked_sprite(jg_day_calendar_sprite);
        draw_masked_sprite(jg_money_panel_sprite);
        jg_life_cap_sprite->frame = 2;
        jg_life_cap_sprite->x = 216;
        jg_life_cap_sprite->y = 186;
        i = 0;
        for (; i <= 3 - jg_attempt_number; ++i) {
            draw_masked_sprite(jg_life_cap_sprite);
            jg_life_cap_sprite->frame--;
            jg_life_cap_sprite->x += 32;
        }
        draw_decimal_value(174, 181, total_money, 1, 0, 1);
        if (game_day < 10)
            draw_decimal_value(18, 185, (long)game_day, 0, 0, 0);
        else
            draw_decimal_value(14, 185, (long)game_day, 0, 0, 0);
    }
    *screen_foreground_pen = 17;
    DRAW_LINE(0, top, 319, top);
    *screen_foreground_pen = saved_pen;
}

/* The later steps of a throw and of a laugh have other durations; the first ones keep what the memory held. */
jg_initialize_monkeys()
{
    int i;
    struct Monkey *monkey;

    for (i = 0; i < 2; i++) {
        jg_monkey_climb_down_steps[i].sprite = jg_monkey_sprite;
        jg_monkey_climb_up_steps[i].sprite = jg_monkey_sprite;
    }
    jg_monkey_climb_down_steps[0].frame = 0;
    jg_monkey_climb_down_steps[0].y = 0;
    jg_monkey_climb_down_steps[1].frame = 1;
    jg_monkey_climb_down_steps[1].y = 12;
    jg_monkey_climb_up_steps[0].frame = 0;
    jg_monkey_climb_up_steps[1].frame = 1;
    jg_monkey_climb_up_steps[1].y = 12;
    for (i = 0; i < 3; i++)
        jg_monkey_throw_steps[i].sprite = jg_monkey_sprite;
    jg_monkey_throw_steps[0].frame = 2;
    jg_monkey_throw_steps[0].duration = 5;
    jg_monkey_throw_steps[1].frame = 3;
    jg_monkey_throw_steps[1].duration = 128;
    jg_monkey_throw_steps[2].frame = 1;
    for (i = 0; i < 12; i++)
        jg_monkey_laugh_steps[i].sprite = jg_monkey_sprite;
    jg_monkey_laugh_steps[0].frame = 4;
    jg_monkey_laugh_steps[1].frame = 5;
    jg_monkey_laugh_steps[1].duration = 2;
    jg_monkey_laugh_steps[2].frame = 4;
    jg_monkey_laugh_steps[3].frame = 5;
    jg_monkey_laugh_steps[3].duration = 2;
    jg_monkey_laugh_steps[4].frame = 4;
    jg_monkey_laugh_steps[5].frame = 5;
    jg_monkey_laugh_steps[5].duration = 2;
    jg_monkey_laugh_steps[6].frame = 4;
    jg_monkey_laugh_steps[7].frame = 5;
    jg_monkey_laugh_steps[7].duration = 2;
    jg_monkey_laugh_steps[8].frame = 4;
    jg_monkey_laugh_steps[9].frame = 5;
    jg_monkey_laugh_steps[9].duration = 2;
    jg_monkey_laugh_steps[10].frame = 4;
    jg_monkey_laugh_steps[11].frame = 5;
    jg_monkey_laugh_steps[11].duration = 2;
    for (i = 0; i < 5; i++)
        jg_monkey_throw_down_steps[i].sprite = jg_monkey_sprite;
    jg_monkey_throw_down_steps[0].frame = 6;
    jg_monkey_throw_down_steps[0].duration = 3;
    jg_monkey_throw_down_steps[1].frame = 7;
    jg_monkey_throw_down_steps[1].duration = 0;
    jg_monkey_throw_down_steps[2].frame = 7;
    jg_monkey_throw_down_steps[2].duration = 0;
    jg_monkey_throw_down_steps[3].frame = 7;
    jg_monkey_throw_down_steps[3].duration = 64;
    jg_monkey_throw_down_steps[4].frame = 6;
    jg_monkey_throw_down_steps[4].duration = 3;
    switch (difficulty_level) {
    case 0:
        jg_monkey_period = 6;
        break;
    case 1:
        jg_monkey_chances[0] = 50;
        jg_monkey_chances[1] = 75;
        jg_monkey_chances[2] = 75;
        jg_monkey_period = 3;
        break;
    case 2:
        jg_monkey_chances[0] = 75;
        jg_monkey_chances[1] = 75;
        jg_monkey_chances[2] = 85;
        jg_monkey_period = 2;
        break;
    }
    for (i = 0; i < 6; i++) {
        monkey = &jg_monkeys[i];
        monkey->x = monkey->home_x;
        monkey->state = MONKEY_IS_AWAY;
        monkey->coconut_flies = 0;
        monkey->countdown = jg_monkey_period;
        jg_redraw_monkey(i, OF_MONKEY_BACKGROUND);
        jg_start_animation_sequence(OF_MONKEY, &monkey->animation, MONKEY_IS_AWAY, monkey->x, monkey->y);
    }
}

/* "M": the monkeys. */
jg_parse_monkeys(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Monkey *monkey;

    line = find_character(text, 'M');
    sscanf(line, "M %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, "%d ", &number) < 1) {
            report_loader_error(901);
            goto next_row;
        }
        monkey = &jg_monkeys[number];
        if (sscanf(line, "%*d %d %d %d %d %d %d\n",
                   &monkey->tiles[0], &monkey->tiles[1], &monkey->tiles[2], &monkey->x,
                   &monkey->y, &monkey->climbs) != 6)
            goto bad_row;
        monkey->home_x = monkey->x;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(902);
    next_row:
        ;
    }
}

jg_draw_monkey(number)
int number;
{
    struct Monkey *monkey;

    monkey = &jg_monkeys[number];
    if (monkey->state != MONKEY_IS_AWAY)
        jg_draw_animation(&monkey->animation);
    monkey->previous_x = monkey->drawn_x;
    monkey->previous_y = monkey->drawn_y;
    monkey->drawn_y = monkey->y;
    monkey->drawn_x = monkey->x;
}

jg_redraw_monkey(number, who)
int number;
int who;
{
    struct Monkey *monkey;

    monkey = &jg_monkeys[number];
    monkey->animation.draws = 2;
    if (monkey->animation.redrawn_by == 0 || who == OF_MONKEY_BACKGROUND)
        monkey->animation.redrawn_by = who;
    if (who == OF_MONKEY_BACKGROUND) {
        jg_queue_background_restore_rectangle(monkey->previous_x, monkey->previous_y, 64, 74, number + 1);
        if (monkey->tiles[0])
            jg_redraw_tile(monkey->tiles[0], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[1])
            jg_redraw_tile(monkey->tiles[1], OF_MONKEY_BACKGROUND);
        if (monkey->tiles[2])
            jg_redraw_tile(monkey->tiles[2], OF_MONKEY_BACKGROUND);
    }
}

/* One decision of a monkey each few passes: to climb towards the player's height, to throw a coconut
 * along the branches or to let one fall on him. */
jg_update_monkey(number)
int number;
{
    struct Monkey *monkey;
    int must_be_drawn;
    int is_new_state;
    int is_at_end;

    monkey = &jg_monkeys[number];
    must_be_drawn = 0;
    is_new_state = 0;
    is_at_end = jg_animation_is_at_last_step(&monkey->animation);
    monkey->countdown--;
    must_be_drawn = 1;
    switch (monkey->state) {
    case MONKEY_IS_AWAY:
        if (monkey->countdown == 0) {
            if (monkey->x > jg_player_x && monkey->climbs != 0 &&
                (int)next_random_number() % 100 < 75) {
                monkey->state = MONKEY_CLIMBS_DOWN;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->x > (PLAYER_MIDDLE_X - 32) &&
                       (int)next_random_number() % 100 < 75) {
                monkey->state = MONKEY_IS_ABOVE;
                monkey->y = 8;
                jg_monkey_side_step = (jg_player_x - monkey->x + 12) % 64;
                monkey->x = monkey->home_x + jg_monkey_side_step;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        }
        break;
    case MONKEY_IS_ABOVE:
        if (monkey->x < (PLAYER_MIDDLE_X - 64)) {
            monkey->state = MONKEY_IS_AWAY;
            monkey->x = monkey->home_x;
            must_be_drawn = 1;
            is_new_state = 1;
        } else if (monkey->coconut_flies == 0 &&
                   (int)next_random_number() % 100 < jg_monkey_chances[2]) {
            monkey->state = MONKEY_THROWS_DOWN;
            jg_coconut_thrower = number;
            monkey->coconut_flies = 1;
            monkey->coconut_falls = 3;
            monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 8;
            monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 28;
            must_be_drawn = 1;
            is_new_state = 1;
        }
        break;
    case MONKEY_THROWS_DOWN:
        if (monkey->countdown == 0)
            goto throw_down;
        goto throw_down_done;
    throw_down:
        if (is_at_end) {
            monkey->state = MONKEY_IS_AWAY;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 2)
                play_sound(96);
            jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
        }
    throw_down_done:
        break;
    case MONKEY_CLIMBS_DOWN:
        if (monkey->countdown == 0)
            goto climb_down;
        goto climb_down_done;
    climb_down:
        if (is_at_end) {
            monkey->y += 12;
            if (monkey->y > 80) {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 28 < jg_player_y + 32) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
        }
    climb_down_done:
        break;
    case MONKEY_CLIMBS_UP:
        if (monkey->countdown == 0)
            goto climb_up;
        goto climb_up_done;
    climb_up:
        if (is_at_end) {
            monkey->y -= 12;
            if (monkey->y < 16) {
                monkey->state = MONKEY_IS_AWAY;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (monkey->y + 32 > jg_player_y + 32 || monkey->x < jg_player_x) {
                must_be_drawn = 1;
                is_new_state = 1;
            } else {
                monkey->state = MONKEY_WAITS;
                must_be_drawn = 1;
                is_new_state = 1;
            }
        } else {
            jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
        }
    climb_up_done:
        break;
    case MONKEY_WAITS:
        if (monkey->countdown <= 0) {
            if ((int)next_random_number() % 100 < jg_monkey_chances[0]) {
                if (monkey->coconut_flies == 0 && (PLAYER_MIDDLE_X) <= monkey->x) {
                    monkey->state = MONKEY_THROWS;
                    jg_coconut_sound_is_due = 1;
                    must_be_drawn = 1;
                    is_new_state = 1;
                    jg_coconut_thrower = number;
                    jg_coconut_has_left_hand = 0;
                    monkey->coconut_flies = 1;
                    monkey->coconut_falls = 0;
                    monkey->coconut_x = monkey->coconut_previous_x = monkey->coconut_drawn_x = monkey->x + 44;
                    monkey->coconut_y = monkey->coconut_previous_y = monkey->coconut_drawn_y = monkey->y + 22;
                }
            } else if ((int)next_random_number() % 100 < jg_monkey_chances[1]) {
                if (integer_within_inclusive_range(monkey->x - 32, PLAYER_MIDDLE_X, monkey->x + 32) != 0 ||
                    monkey->x < jg_player_x) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 < jg_player_y && monkey->y < 80) {
                    monkey->state = MONKEY_CLIMBS_DOWN;
                    must_be_drawn = 1;
                    is_new_state = 1;
                } else if (monkey->y + 20 > jg_player_y + 32) {
                    monkey->state = MONKEY_CLIMBS_UP;
                    must_be_drawn = 1;
                    is_new_state = 1;
                }
            }
        }
        break;
    case MONKEY_THROWS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            if (monkey->animation.step == 1 && jg_coconut_sound_is_due != 0) {
                play_sound(96);
                jg_coconut_sound_is_due = 0;
                jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
            } else {
                jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
            }
        }
        break;
    case MONKEY_LAUGHS:
        if (is_at_end) {
            monkey->state = MONKEY_WAITS;
            must_be_drawn = 1;
            is_new_state = 1;
        } else
            jg_advance_animation_sequence(OF_MONKEY, &monkey->animation);
        break;
    }
    if (jg_full_redraw_countdown != 0 || must_be_drawn)
        jg_redraw_monkey(number, OF_MONKEY_BACKGROUND);
    if (is_new_state)
        jg_start_animation_sequence(OF_MONKEY, &monkey->animation, monkey->state, monkey->x, monkey->y);
    if (monkey->countdown <= 0)
        monkey->countdown = jg_monkey_period;
}

/* A coconut flies left until it leaves the screen, or falls until it reaches the river. */
jg_move_coconut(number)
int number;
{
    struct Monkey *monkey;
    int part;

    monkey = &jg_monkeys[number];
    if (monkey->coconut_flies != 1)
        goto done;
    if (monkey->animation.step == 0)
        goto fall;
    if (monkey->coconut_falls != 0)
        goto fall;
    if (monkey->coconut_x > jg_camera_x - 16)
        goto is_on_screen;
    monkey->state = MONKEY_WAITS;
    monkey->coconut_flies = 0;
    jg_coconut_thrower = 0;
    jg_start_animation_sequence(OF_MONKEY, &monkey->animation, MONKEY_WAITS, monkey->x, monkey->y);
    goto moved;
is_on_screen:
    if (monkey->coconut_x < jg_camera_x + 320)
        goto fly;
    monkey->coconut_flies = 0;
    goto moved;
fly:
    if (jg_coconut_has_left_hand)
        goto fly_on;
    jg_coconut_has_left_hand = 1;
    monkey->coconut_x -= 32;
    goto moved;
fly_on:
    monkey->coconut_x -= 8;
moved:
    goto redraw;
fall:
    if (monkey->coconut_falls != 3)
        goto redraw;
    if (monkey->animation.step <= 2)
        goto redraw;
    monkey->coconut_y += 8;
    if (monkey->coconut_y < 169)
        goto redraw;
    monkey->state = MONKEY_IS_ABOVE;
    monkey->coconut_flies = 0;
    jg_start_animation_sequence(OF_MONKEY, &monkey->animation, MONKEY_IS_ABOVE, monkey->x, monkey->y);
redraw:
    jg_queue_background_restore_rectangle(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    jg_redraw_tiles_in_rectangle(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, OF_COCONUT);
    part = monkey->coconut_previous_x / PART_WIDTH;
    if (jg_screen_parts[part].twig)
        jg_redraw_twig(jg_screen_parts[part].twig, OF_COCONUT);
done:
    ;
}

jg_draw_coconut(number)
int number;
{
    struct Monkey *monkey;

    monkey = &jg_monkeys[number];
    if (monkey->coconut_flies) {
        jg_coconut_sprite->x = monkey->coconut_x - jg_camera_x;
        jg_coconut_sprite->y = monkey->coconut_y;
        jg_coconut_sprite->frame = 0;
        if (jg_coconut_sprite->x > 0)
            if (jg_coconut_sprite->y < 154)
                draw_masked_sprite(jg_coconut_sprite);
        monkey->coconut_previous_x = monkey->coconut_drawn_x;
        monkey->coconut_previous_y = monkey->coconut_drawn_y;
        monkey->coconut_drawn_x = jg_coconut_sprite->x + jg_camera_x;
        monkey->coconut_drawn_y = jg_coconut_sprite->y;
    }
}

/* Returns 0 when the monkey has no coconut in the air. */
jg_get_coconut_position(number, x, y)
int number, *x, *y;
{
    struct Monkey *monkey;

    monkey = &jg_monkeys[number];
    if (monkey->coconut_flies) {
        *x = monkey->coconut_x;
        *y = monkey->coconut_y;
    }
    return monkey->coconut_flies;
}

jg_check_coconut_hit(number)
int number;
{
    int x;
    int y;
    struct Monkey *monkey;
    int is_hit;

    x = PLAYER_MIDDLE_X;
    y = jg_player_y + 16;
    monkey = &jg_monkeys[number];
    is_hit = 0;
    if (monkey->coconut_flies != 0) {
        is_hit = rectangles_intersect(x - 4, y - 6, x + 4, y + 6,
                                      monkey->coconut_x + 4, monkey->coconut_y + 2,
                                      monkey->coconut_x + 8, monkey->coconut_y + 12);
    }
    if (is_hit != 0) {
        if (monkey->coconut_falls == 0) {
            monkey->state = MONKEY_LAUGHS;
            jg_start_animation_sequence(OF_MONKEY, &monkey->animation, MONKEY_LAUGHS, monkey->x, monkey->y);
        } else if (jg_player_on_hippo != 0) {
            jg_sink_hippo(jg_ridden_hippo);
            jg_player_on_hippo = 0;
        }
        jg_player_state = FALL;
        jg_select_player_animation(FALL);
        monkey->coconut_flies = 0;
        jg_queue_background_restore_rectangle(monkey->coconut_previous_x, monkey->coconut_previous_y, 24, 16, number + 12);
    }
    return is_hit;
}

/* "F": what floats in the river. */
jg_parse_hippos(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Hippo *hippo;

    line = find_character(text, 'F');
    sscanf(line, "F %d", &rows);
    jg_hippo_count = rows;
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, " %d ", &number) < 1) {
            report_loader_error(1021);
            goto next_row;
        }
        hippo = &jg_hippos[number];
        if (sscanf(line, "%*d %d %d %d\n",
                   &hippo->kind, &hippo->is_there, &hippo->restlessness) != 3)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(1032);
    next_row:
        ;
    }
}

/* Everything in the river starts at rest or on the way up, by chance. */
jg_initialize_hippos()
{
    int i;
    struct Hippo *hippo;

    for (i = 0; i < jg_hippo_count; ++i) {
        hippo = &jg_hippos[i];
        switch (hippo->kind) {
        case HIPPO:
            hippo->depths = 4;
            hippo->height = 32;
            hippo->width = 80;
            break;
        case WATER_RING:
            hippo->depths = 3;
            hippo->height == 20;    /* The original compares here, it does not set the height. */
            hippo->width = 80;
            break;
        default:
            report_loader_error(4555);
            break;
        }
        hippo->y = 154 - hippo->height / 4 - 1;
        hippo->drawn_y = hippo->y;
        hippo->previous_y = hippo->drawn_y;
        if ((unsigned)next_random_number() % 10 < 5) {
            hippo->depth = 0;
            hippo->movement = SINKING;
        } else {
            hippo->depth = hippo->depths - 1;
            hippo->movement = RISING;
        }
        jg_redraw_hippo(i, OF_HIPPO);
    }
    jg_river_wait = 2;
    jg_first_hippo = (unsigned)next_random_number() % jg_hippo_count;
    switch (difficulty_level) {
    case 0:
        jg_hippo_turn_chance = 1;
        break;
    case 1:
        jg_hippo_turn_chance = 2;
        break;
    case 2:
        jg_hippo_turn_chance = 3;
        break;
    }
}

jg_draw_hippos()
{
    int screen;
    int first;
    int i;
    int x;
    int y;
    struct Hippo *hippo;
    int hippo_x;
    int hippo_y;

    screen = jg_camera_x / HIPPO_DISTANCE;
    first = (jg_first_hippo + screen) % jg_hippo_count;
    for (i = 0; i < 4; ++i) {
        hippo = &jg_hippos[(first + i) % jg_hippo_count];
        if (hippo->is_there == 1) {
            hippo_x = (screen + i - 1) * HIPPO_DISTANCE + jg_river_offset;
            hippo_y = hippo->y;
            if (jg_coconut_thrower && jg_get_coconut_position(jg_coconut_thrower, &x, &y) &&
                point_inside_rectangle(hippo_x, hippo_y - hippo->height, x, y,
                                       hippo->width + hippo_x, hippo->height + hippo_y))
                jg_redraw_hippo((first + i) % jg_hippo_count, OF_MONKEY_BACKGROUND);
            if (hippo->draws > 0 && hippo->depth < hippo->depths) {
                switch (hippo->kind) {
                case HIPPO:
                    jg_hippo_sprite->frame = LOW_BYTE(hippo->depth);
                    jg_hippo_sprite->x = hippo_x - jg_camera_x;
                    jg_hippo_sprite->y = hippo_y;
                    if (jg_hippo_sprite->x < 320)
                        draw_masked_sprite(jg_hippo_sprite);
                    break;
                case WATER_RING:
                    jg_water_effect_sprite->frame = LOW_BYTE(hippo->depth);
                    jg_water_effect_sprite->x = hippo_x - jg_camera_x;
                    jg_water_effect_sprite->y = hippo_y;
                    if (jg_water_effect_sprite->x < 320)
                        draw_masked_sprite(jg_water_effect_sprite);
                    break;
                }
                --hippo->draws;
                if (hippo->draws == 0)
                    hippo->redrawn_by = 0;
            }
            hippo->previous_x = hippo->x;
            hippo->previous_y = hippo->drawn_y;
            hippo->x = hippo_x;
            hippo->drawn_y = hippo_y;
        }
    }
}

/* Every second pass the river flows on and each hippo in it may rise or sink a step. */
jg_update_hippos()
{
    int screen;
    int first;
    struct Hippo *hippo;
    int i;
    int number;

    if (jg_camera_is_scrolling)
        jg_river_wait = 3;
    else if (jg_river_wait <= 0)
        jg_river_wait = 2;
    --jg_river_wait;
    screen = jg_camera_x / HIPPO_DISTANCE;
    first = (jg_first_hippo + screen) % jg_hippo_count;
    for (i = 0; i < 5; ++i) {
        hippo = &jg_hippos[(first + i) % jg_hippo_count];
        number = (first + i) % jg_hippo_count;
        if (jg_river_wait == 0) {
            if (hippo->is_there && hippo->x + hippo->width > 1168) {
                if (hippo->depth < hippo->depths)
                    ++hippo->depth;
            } else if (hippo->is_there == 1 &&
                       (unsigned)(next_random_number() & 15) < (unsigned)hippo->restlessness) {
                if (hippo->movement == RISING) {
                    if (hippo->depth <= 0 &&
                        (unsigned)(next_random_number() & 15) < (unsigned)jg_hippo_turn_chance)
                        hippo->movement = SINKING;
                    else if (hippo->depth > 0)
                        --hippo->depth;
                } else if (hippo->movement == SINKING) {
                    if (hippo->depth >= hippo->depths &&
                        (unsigned)(next_random_number() & 15) < (unsigned)jg_hippo_turn_chance)
                        hippo->movement = RISING;
                    else if (hippo->depth < hippo->depths)
                        ++hippo->depth;
                }
            }
            jg_redraw_hippo(number, OF_HIPPO);
        }
        if ((jg_player_y + 16) >> 5 >= 3)
            jg_redraw_hippo(number, OF_PLAYER);
        else if (jg_full_redraw_countdown)
            jg_redraw_hippo(number, OF_HIPPO);
    }
    if (jg_river_wait == 0) {
        jg_river_offset += 4;
        if (jg_river_offset >= HIPPO_DISTANCE) {
            jg_river_offset = 0;
            --jg_first_hippo;
            if (jg_first_hippo < 0)
                jg_first_hippo = jg_hippo_count - 1;
        }
    }
}

/* The number of the hippo that carries somebody at x, or -1. */
int jg_find_hippo_at(x)
int x;
{
    struct Hippo *hippo;
    int screen;
    int number;
    int hippo_x;
    int result;

    result = -1;
    screen = x / HIPPO_DISTANCE + 1;
    if (x % HIPPO_DISTANCE < jg_river_offset)
        --screen;
    hippo_x = (screen - 1) * HIPPO_DISTANCE + jg_river_offset;
    number = (jg_first_hippo + screen) % jg_hippo_count;
    hippo = &jg_hippos[number];
    if (hippo->is_there == 1 && hippo->depth < hippo->depths)
        if (integer_within_inclusive_range(hippo->depth + hippo_x + 10, PLAYER_MIDDLE_X, hippo->width + hippo_x))
            result = number;
    return result;
}

jg_hippo_is_under_water(number)
int number;
{
    return jg_hippos[number].depth == 4;
}

jg_sink_hippo(number)
int number;
{
    jg_hippos[number].depth = jg_hippos[number].depths;
    jg_redraw_hippo(number, OF_HIPPO);
}

jg_board_hippo(number)
int number;
{
    struct Hippo *unused;

    unused = &jg_hippos[number];
    jg_ridden_hippo_y = 0;
    Delay(5L);
    play_sound(91);
}

jg_redraw_hippo(number, who)
int number;
int who;
{
    struct Hippo *hippo;

    hippo = &jg_hippos[number];
    hippo->draws = 2;
    if (hippo->redrawn_by == 0 || who == OF_HIPPO)
        hippo->redrawn_by = who;
    if (who == OF_HIPPO)
        jg_queue_background_restore_rectangle(hippo->previous_x, hippo->previous_y, 88, 30, number % 4 + 18);
}

/* The player flows and sinks with his hippo; without it he falls into the water. */
void jg_ride_hippo(number, x, y)
int number;
int *x;
int *y;
{
    struct Hippo *hippo;
    int hippo_y;

    hippo = &jg_hippos[number];
    if (hippo->depth >= hippo->depths || jg_find_hippo_at(*x) < 0) {
        jg_player_on_hippo = 0;
        jg_ridden_hippo = 0;
        jg_player_state = SPLASH;
        jg_select_player_animation(SPLASH);
    } else if (jg_river_wait == 0) {
        *x += 4;
        hippo_y = hippo->depth * 2 + hippo->y - 26;
        if (jg_ridden_hippo_y == 0)
            jg_ridden_hippo_y = jg_player_y;
        *y += hippo_y - jg_ridden_hippo_y;
        jg_ridden_hippo_y = hippo_y;
    }
}

/* A monkey that is away has no steps: the record keeps what the animation before it left. */
jg_start_animation_sequence(whose, animation, kind, x, y)
int whose;
struct Animation *animation;
int kind;
int x;
int y;
{
    animation->step = 0;
    animation->kind = kind;
    animation->x = x;
    animation->y = y;
    switch (whose) {
    case BIRD_ANIMATION:
        animation->shown = jg_bird_steps;
        animation->steps = 4;
        play_sound(89);
        break;
    case PLATFORM_ANIMATION:
        switch (kind) {
        case PLATFORM_AT_REST:
            animation->steps = 1;
            animation->shown = jg_platform_steps;
            break;
        case PLATFORM_TILTS:
            animation->steps = 6;
            animation->shown = jg_platform_steps;
            break;
        }
        break;
    case TWIG_ANIMATION:
        switch (kind) {
        case TWIG_AT_REST:
            animation->steps = 0;
            animation->shown = jg_twig_steps;
            break;
        case TWIG_BENT:
            animation->steps = 0;
            animation->shown = &jg_twig_steps[1];
            break;
        case TWIG_SNAPS:
            animation->steps = 3;
            animation->shown = jg_twig_snap_steps;
            break;
        }
        break;
    case OF_SNAKE:
        switch (kind) {
        case SNAKE_WAITS:
            animation->steps = 1;
            animation->shown = jg_snake_steps;
            break;
        case SNAKE_BITES:
            animation->steps = 5;
            animation->shown = &jg_snake_steps[1];
            break;
        }
        break;
    case OF_MONKEY:
        switch (kind) {
        case MONKEY_CLIMBS_DOWN:
            animation->steps = 2;
            animation->shown = jg_monkey_climb_down_steps;
            break;
        case MONKEY_CLIMBS_UP:
            animation->steps = 2;
            animation->shown = jg_monkey_climb_up_steps;
            break;
        case MONKEY_THROWS:
            animation->steps = 3;
            animation->shown = jg_monkey_throw_steps;
            break;
        case MONKEY_WAITS:
            animation->steps = 0;
            animation->shown = jg_monkey_wait_steps;
            break;
        case MONKEY_LAUGHS:
            animation->steps = 12;
            animation->shown = jg_monkey_laugh_steps;
            play_sound(NO_SOUND);
            Delay(5L);
            play_sound(97);
            break;
        case MONKEY_THROWS_DOWN:
            animation->steps = 5;
            animation->shown = jg_monkey_throw_down_steps;
            break;
        case MONKEY_IS_ABOVE:
            animation->steps = 0;
            animation->shown = jg_monkey_throw_down_steps;
            break;
        }
        break;
    }
    animation->countdown = animation->shown->duration;
}

/* The bird and the platforms start again after their last step. */
jg_advance_animation_sequence(whose, animation)
int whose;
struct Animation *animation;
{
    if (animation->countdown > 0)
        animation->countdown--;
    else {
        animation->step++;
        if (animation->step < animation->steps && animation->shown)
            animation->shown++;
        switch (whose) {
        case BIRD_ANIMATION:
            if (animation->kind && animation->step >= animation->steps) {
                animation->step = 0;
                animation->steps = 4;
                animation->shown = jg_bird_steps;
            }
            break;
        case PLATFORM_ANIMATION:
            switch (animation->kind) {
            case PLATFORM_AT_REST:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 1;
                    animation->shown = jg_platform_steps;
                }
                break;
            case PLATFORM_TILTS:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 6;
                    animation->shown = jg_platform_steps;
                    play_sound(94);
                } else if (animation->step == 3)
                    play_sound(87);
                break;
            }
            break;
        }
        if (animation->step < animation->steps && animation->shown)
            animation->countdown = animation->shown->duration;
    }
}

jg_animation_is_at_last_step(animation)
struct Animation *animation;
{
    return animation->step >= animation->steps - 1;
}

jg_draw_animation(animation)
struct Animation *animation;
{
    struct Step *step;
    struct Sprite *sprite;

    step = animation->shown;
    sprite = step->sprite;
    if (animation->draws > 0) {
        sprite->x = animation->x + step->x - jg_camera_x;
        sprite->y = animation->y + step->y;
        sprite->frame = (char)step->frame;
        draw_masked_sprite(sprite);
        animation->draws--;
        if (animation->draws == 0)
            animation->redrawn_by = 0;
    }
}

/* Each thing has its own place in the queue, so a later rectangle of the same thing replaces an earlier
 * one. A rectangle over the right edge is cut 8 pixels too late. */
jg_queue_background_restore_rectangle(x, y, width, height, place)
int x;
int y;
int width;
int height;
int place;
{
    struct Rectangle *rectangle;

    rectangle = &jg_restore_queue[place];
    if (jg_full_redraw_countdown < 2) {
        x -= jg_camera_x;
        if (x < 0) {
            width += x;
            if (width <= 0)
                return;
            x = 0;
        } else {
            if (x >= 320)
                return;
            if (x + width > 320)
                width = 320 - x + 8;
        }
        if (y < 0) {
            height += y;
            if (height <= 0)
                return;
            y = 0;
        } else {
            if (y > PLAY_HEIGHT)
                return;
            if (y + height > PLAY_HEIGHT)
                height = PLAY_HEIGHT - y;
        }
        if (height <= 0)
            return;
        if (width <= 0)
            return;
        rectangle->passes = 2;
        rectangle->x = x;
        rectangle->y = y;
        rectangle->width = width;
        rectangle->height = height;
        rectangle->place = place;
    }
}

jg_restore_background_rectangles()
{
    struct Rectangle *rectangle;

    for (rectangle = jg_restore_queue; rectangle - jg_restore_queue < 40; rectangle++)
        if (rectangle->passes) {
            rectangle->passes--;
            if (rectangle->width > 0)
                if (rectangle->height > 0)
                    BltBitMap(archive_image_bitmap, (long)rectangle->x, (long)rectangle->y,
                              active_screen_bitmap, (long)rectangle->x, (long)rectangle->y,
                              (long)rectangle->width, (long)rectangle->height, 192L, 255L, 0L);
        }
}

jg_clear_background_restore_queue()
{
    struct Rectangle *rectangle;

    for (rectangle = jg_restore_queue; rectangle - jg_restore_queue < 40; rectangle++)
        rectangle->passes = 0;
}

/* The jungle is one picture of a tree, 104 pixels wide, side by side. The leaves come on top. When the
 * camera has come to rest, the picture becomes the background things are restored from. */
jg_redraw_scrolled_scene_region(camera_x, x, width, is_background)
int camera_x, x, width, is_background;
{
    int part, last, step, screen_x, done, unused;

    screen_x = x;
    done = 0;
    part = (camera_x + 48) % PART_WIDTH;
    while (done < width) {
        step = (PART_WIDTH - part < width - done) ? (PART_WIDTH - part) : (width - done);
        BltBitMap(jg_scrolling_bitmap, (long)part, 0L, active_screen_bitmap, (long)screen_x, 0L,
                  (long)step, 176L, 192L, 255L, 0L);
        done += step;
        screen_x += step;
        part = 0;
    }
    jg_draw_visible_platforms();
    part = camera_x / PART_WIDTH;
    last = (camera_x + 320) / PART_WIDTH;
    for (; part <= last; part++) {
        if (jg_screen_parts[part].snake && jg_player_state != BITTEN)
            jg_draw_snake(jg_screen_parts[part].snake);
    }
    if (is_background) {
        BltBitMap(active_screen_bitmap, (long)x, 0L, archive_image_bitmap, (long)x, 0L,
                  (long)width, 200L, 192L, 255L, 0L);
        jg_drawn_camera_x = jg_camera_x;
    }
}

jg_reset_camera_scroll()
{
    jg_camera_x = 0;
    jg_drawn_camera_x %= 320;
}

jg_initialize_scrolling_scene()
{
    SetRast(screen_rast_port, 0L);
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 176L, 192L, 255L, 0L);
    jg_tree_bitmap->x = 48;
    jg_tree_bitmap->y = 0;
    jg_tree_bitmap->frame = 1;
    draw_masked_sprite(jg_tree_bitmap);
    jg_scrolling_bitmap = AllocBM(128, 176);
    BltBitMap(active_screen_bitmap, 56L, 0L, jg_scrolling_bitmap, 0L, 0L, 104L, 176L, 192L, 255L, 0L);
    jg_drawn_camera_x = 0;
    jg_camera_x = 0;
}

int jg_free_scrolling_bitmap()
{
    return free_bitmap(jg_scrolling_bitmap);
}

jg_advance_player_animation()
{
    if (jg_player_step_duration > 0) {
        jg_player_step_duration--;
    } else {
        jg_player_step_index++;
        if (jg_player_step_index < jg_player_step_last)
            if (jg_player_step != 0) {
                jg_player_step++;
                jg_player_x += jg_player_step->x;
                jg_player_y += jg_player_step->y;
                jg_player_sprite = jg_player_step->sprite;
                jg_player_sprite->frame = (char)jg_player_step->frame;
                jg_player_step_duration = jg_player_step->duration;
            }
    }
}

/* Starts the animation of a state and takes its first step. A hanging player leans with the vine. */
jg_select_player_animation(state)
int state;
{
    int top_x;
    int top_y;

    jg_player_step_index = 0;
    jg_player_step_duration = 0;
    jg_player_state_is_new = 1;
    jg_player_step = 0;
    switch (state) {
    case CLIMB_UP:
        jg_player_step_last = 7;
        jg_player_step = jg_climb_up_steps;
        break;
    case CLIMB_DOWN:
        jg_player_step_last = 7;
        jg_player_step = jg_climb_down_steps;
        break;
    case SPLASH:
        play_sound(88);
        jg_player_y = 142;
        jg_player_step_last = 5;
        jg_player_step = jg_splash_steps;
        break;
    case REACH_UP:
        jg_player_step_last = 3;
        jg_player_step = jg_reach_up_steps;
        break;
    case JUMP:
        jg_player_step_last = 5;
        jg_player_step = (jg_player_faces_right == 0) ? jg_jump_left_steps : jg_jump_right_steps;
        play_sound(100);
        break;
    case REACH_RIGHT:
        jg_player_step_last = 2;
        jg_player_step = jg_reach_right_steps;
        break;
    case REACH_LEFT:
        jg_player_step_last = 2;
        jg_player_step = jg_reach_left_steps;
        break;
    case KNOCKED:
        jg_player_step_last = 1;
        jg_player_step = jg_knocked_steps;
        break;
    case BITTEN:
        jg_player_step_last = 0;
        break;
    case CLIMB_FROM_HIPPO:
        jg_player_step_last = 7;
        jg_player_step = jg_climb_from_hippo_steps;
        break;
    case CLIMB_TO_RIVER:
        jg_player_step_last = 7;
        jg_player_step = jg_climb_to_river_steps;
        break;
    case JUMP_OFF:
        jg_player_step_last = 9;
        jg_player_step = (jg_player_faces_right == 1) ? jg_jump_off_right_steps : jg_jump_off_left_steps;
        break;
    case DUCK:
        jg_player_step_last = 3;
        jg_player_step = (jg_player_faces_right == 1) ? jg_duck_right_steps : jg_duck_left_steps;
        break;
    case LEAP:
        jg_player_step_last = 8;
        jg_player_step = (jg_player_faces_right == 1) ? jg_leap_right_steps : jg_leap_left_steps;
        break;
    case STAND:
        jg_player_step_last = 0;
        jg_player_step = (jg_player_faces_right == 1) ? jg_stand_steps : &jg_stand_steps[1];
        break;
    case WALK:
        if (jg_player_steps_with_left_foot != 0) {
            jg_player_step_index = 0;
            jg_player_step_last = 5;
        } else {
            jg_player_step_index = 5;
            jg_player_step_last = 10;
        }
        if (jg_player_faces_right == 1)
            jg_player_step = &jg_walk_right_steps[jg_player_step_index];
        else
            jg_player_step = &jg_walk_left_steps[jg_player_step_index];
        break;
    case FALL:
        jg_player_on_hippo = 0;
        jg_player_on_platform = 0;
        jg_player_step_last = 0;
        jg_player_sprite = jg_nephew_wide_sprite;
        if (jg_player_faces_right == 1)
            jg_player_sprite->frame = 1;
        else
            jg_player_sprite->frame = 3;
        play_sound(15);
        break;
    case HANG:
        jg_player_step_last = 1;
        jg_player_sprite = jg_nephew_narrow_sprite;
        jg_get_vine_ends(jg_held_vine, &top_x, &top_y, &jg_player_x, &jg_player_y);
        if (jg_player_x < top_x) {
            jg_player_sprite->frame = (jg_player_faces_right == 1) ? 28 : 30;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 12;
                jg_player_y += 8;
            } else {
                jg_player_x -= 3;
                jg_player_y += 9;
            }
        } else if (jg_player_x > top_x) {
            jg_player_sprite->frame = (jg_player_faces_right == 1) ? 29 : 31;
            if (jg_player_faces_right == 0) {
                jg_player_x += 0;
                jg_player_y += 10;
            } else {
                jg_player_x += 10;
                jg_player_y += 17;
            }
        } else {
            jg_player_sprite->frame = (jg_player_faces_right == 1) ? 23 : 27;
            if (jg_player_faces_right == 0) {
                jg_player_x -= 6;
                jg_player_y += 22;
            } else {
                jg_player_x += 1;
                jg_player_y += 22;
            }
        }
        jg_player_x -= 6;
        jg_player_y -= 21;
        break;
    }
    if (jg_player_step != 0) {
        jg_player_sprite = jg_player_step->sprite;
        jg_player_x += jg_player_step->x;
        jg_player_y += jg_player_step->y;
        jg_player_sprite->frame = (char)jg_player_step->frame;
        jg_player_step_duration = jg_player_step->duration;
    }
}

/* The more difficult the game, the longer a twig stays bent and the more often it snaps. */
jg_initialize_twigs()
{
    struct Twig *twig;
    int i;

    for (i = 0; i < 3; i++) {
        jg_twig_unused_steps[(long)i].sprite = jg_twig_sprite;
        jg_twig_snap_steps[(long)i].sprite = jg_twig_sprite;
        jg_twig_unused_steps[(long)i].duration = 1;
        jg_twig_snap_steps[(long)i].duration = 1;
    }
    jg_twig_unused_steps[0].frame = 6;
    jg_twig_unused_steps[1].frame = 7;
    jg_twig_unused_steps[2].frame = 6;
    jg_twig_snap_steps[0].frame = 2;
    jg_twig_snap_steps[1].frame = 3;
    jg_twig_snap_steps[2].frame = 2;
    for (i = 0; i < 4; i++)
        jg_twig_steps[(long)i].sprite = jg_twig_sprite;
    jg_twig_steps[0].frame = 0;
    jg_twig_steps[1].frame = 1;
    jg_twig_steps[2].frame = 4;
    jg_twig_steps[3].frame = 5;
    for (i = 0; i < 5; i++) {
        twig = &jg_twigs[i];
        twig->x = twig->column * COLUMN_WIDTH;
        twig->y = twig->row * 32 + 32;
        twig->state = TWIG_AT_REST;
        jg_redraw_twig(i, OF_TWIG);
        jg_start_animation_sequence(TWIG_ANIMATION, &twig->animation, TWIG_AT_REST, twig->x, twig->y);
    }
    switch (difficulty_level) {
    case 0:
        jg_twig_rest_chance = 80;
        jg_twig_snap_chance = 75;
        jg_twig_period = 20;
        break;
    case 1:
        jg_twig_rest_chance = 70;
        jg_twig_snap_chance = 85;
        jg_twig_period = 20;
        break;
    case 2:
        jg_twig_rest_chance = 60;
        jg_twig_snap_chance = 90;
        jg_twig_period = 10;
        break;
    }
    jg_twig_countdown = jg_twig_period * 3;
}

/* "P": the twigs. */
jg_parse_twigs(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Twig *twig;

    line = find_character(text, 'P');
    sscanf(line, "P %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, " %d ", &number) < 1) {
            report_loader_error(435);
            goto next_row;
        }
        twig = &jg_twigs[number];
        if (sscanf(line, "%*d %d %d %d %d %d %d %d %d\n",
                   &twig->tiles[0], &twig->tiles[1], &twig->tiles[2], &twig->x,
                   &twig->y, &twig->column, &twig->row, &twig->purpose_unknown) != 8)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(444);
    next_row:
        ;
    }
}

jg_draw_twig(number)
int number;
{
    struct Twig *twig;

    twig = &jg_twigs[number];
    jg_draw_animation(&twig->animation);
}

/* A bent twig knocks down a player who stands before it. Sometimes it snaps back and strikes. */
jg_update_twig(number)
int number;
{
    struct Twig *twig;
    int must_be_drawn, is_new_state, part;

    twig = &jg_twigs[number];
    must_be_drawn = 0;
    is_new_state = 0;
    if (jg_full_redraw_countdown)
        jg_twig_countdown = jg_twig_period;
    else
        jg_twig_countdown--;
    switch (twig->state) {
    case TWIG_AT_REST:
        if (jg_twig_countdown == 0) {
            twig->state = TWIG_BENT;
            must_be_drawn = 1;
            is_new_state = 1;
        }
        break;
    case TWIG_BENT:
        if (twig->column == jg_player_column && twig->row == PLAYER_FEET_ROW &&
            (jg_player_state == STAND || jg_player_state == WALK || jg_player_state == CLIMB_FROM_HIPPO)) {
            jg_player_state = KNOCKED;
            jg_select_player_animation(KNOCKED);
        }
        if (jg_twig_countdown != 0)
            goto redraw;
        {
            if (((int)next_random_number() % 100) < jg_twig_rest_chance) {
                twig->state = TWIG_AT_REST;
                jg_twig_countdown = jg_twig_period * 3;
                must_be_drawn = 1;
                is_new_state = 1;
            } else if (((int)next_random_number() % 100) < jg_twig_snap_chance) {
                if (point_inside_rectangle(twig->x + 6, twig->y + 12,
                                           jg_player_x + (8 >> jg_player_faces_right), jg_player_y + 16,
                                           twig->x + 58, twig->y + 64) && jg_player_state != HANG) {
                    twig->state = TWIG_SNAPS;
                    must_be_drawn = 1;
                    is_new_state = 1;
                    play_sound(99);
                }
            }
        }
        break;
    case TWIG_SNAPS:
        if (jg_player_state != DUCK) {
            if (point_inside_rectangle(twig->x, twig->y,
                                       jg_player_x + (8 >> jg_player_faces_right), jg_player_y + 16,
                                       twig->x + 64, twig->y + 48)) {
                jg_player_y -= 24;
                if (jg_player_on_hippo)
                    jg_player_on_hippo = 0;
                jg_player_state = FALL;
                jg_select_player_animation(FALL);
            }
        }
        if (jg_animation_is_at_last_step(&twig->animation)) {
            twig->state = TWIG_BENT;
            must_be_drawn = 1;
            is_new_state = 1;
        } else {
            must_be_drawn = 1;
            jg_advance_animation_sequence(TWIG_ANIMATION, &twig->animation);
        }
        break;
    }
redraw:
    if (jg_full_redraw_countdown) {
        jg_redraw_twig(number, BY_CAMERA);
    } else {
        if (must_be_drawn || squared_distance_long(twig->x + 32, twig->y + 24,
                                                   jg_player_x + (8 >> jg_player_faces_right), jg_player_y + 16) < 10000) {
            jg_redraw_twig(number, OF_TWIG);
        } else {
            part = twig->x / PART_WIDTH;
            if (jg_screen_parts[part].vine || jg_screen_parts[part - 1].vine)
                twig->animation.draws++;
        }
    }
    if (is_new_state)
        jg_start_animation_sequence(TWIG_ANIMATION, &twig->animation, twig->state, twig->x, twig->y);
    if (jg_twig_countdown <= 0)
        jg_twig_countdown = jg_twig_period;
}

jg_redraw_twig(number, who)
int number, who;
{
    struct Twig *twig;

    twig = &jg_twigs[number];
    twig->animation.draws = 2;
    if (twig->animation.redrawn_by == 0 || who == OF_TWIG)
        twig->animation.redrawn_by = who;
    if (who == OF_TWIG) {
        jg_queue_background_restore_rectangle(twig->x, twig->y, 64, 48, 11);
        if (twig->tiles[0])
            jg_redraw_tile(twig->tiles[0], OF_TWIG);
        if (twig->tiles[1])
            jg_redraw_tile(twig->tiles[1], OF_TWIG);
        if (twig->tiles[2])
            jg_redraw_tile(twig->tiles[2], OF_TWIG);
    }
}

/* The leaves of the branches on the screen that something touched, then the diamonds on them. */
jg_draw_visible_platforms()
{
    int column, row, first, number, x, y;
    struct Tile *tile;

    if (jg_tiles_need_positions) {
        jg_tiles_need_positions = 0;
        for (column = 0; column < 24; column++) {
            x = column * COLUMN_WIDTH + (!((column & 1) ^ 1) ? -4 : -24);
            for (row = 2; row >= 0; row--) {
                number = jg_tile_map[column][row];
                if (number) {
                    tile = &jg_tiles[(long)number];
                    if (!tile->is_platform) {
                        y = row * 32 + 48;
                        tile->x = x;
                        tile->y = y;
                    }
                }
            }
        }
    }
    first = (jg_camera_x - 12) / COLUMN_WIDTH;
    first = (first < 0) ? 0 : first;
    for (column = 6; column >= 0; column--) {
        for (row = 2; row >= 0; row--) {
            number = jg_tile_map[first + column][row];
            if (number) {
                tile = &jg_tiles[(long)number];
                if (jg_full_redraw_countdown)
                    jg_redraw_tile(number, OF_TILE);
                if (tile->draws > 0 && !tile->is_platform) {
                    jg_foliage_sprite->x = tile->x - jg_camera_x;
                    jg_foliage_sprite->y = tile->y;
                    jg_foliage_sprite->frame = (char)tile->frame;
                    draw_masked_sprite(jg_foliage_sprite);
                    tile->draws--;
                    if (!tile->draws)
                        tile->redrawn_by = 0;
                }
            }
        }
    }
    for (column = 6; column >= 0; column--) {
        x = (column + first) * COLUMN_WIDTH - jg_camera_x;
        for (row = 2; row >= 0; row--) {
            number = jg_tile_map[first + column][row];
            if (number) {
                tile = &jg_tiles[(long)number];
                if (tile->draws > 0) {
                    y = row * 32 + 48;
                    if (jg_tile_has_diamond[number] > 0 && !tile->snake) {
                        jg_diamond_sprite->x = x + 16;
                        jg_diamond_sprite->y = y - 13;
                        draw_masked_sprite(jg_diamond_sprite);
                    }
                }
            }
        }
    }
}

/* The player is given with the size of his picture, so less counts as touched. */
jg_redraw_tiles_in_rectangle(x, y, width, height, who)
int x, y, width, height, who;
{
    int number, column, row, last_column, last_row;

    if (who == OF_PLAYER) {
        last_column = x + width;
        last_row = y + height;
        x = (x - 24) / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = (last_column + 24) / COLUMN_WIDTH;
        last_row = (last_row - 16) >> 5;
    } else {
        last_column = x + width;
        last_row = y + height;
        x = x / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = last_column / COLUMN_WIDTH;
        last_row = (last_row - 48) >> 5;
    }
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    for (column = x; column <= last_column; column++)
        for (row = y; row <= last_row; row++) {
            number = jg_tile_map[column][row];
            if (number)
                jg_redraw_tile(number, who);
        }
}

jg_redraw_tile(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &jg_tiles[number];
    tile->draws = 2;
    if (tile->redrawn_by == 0 || who == OF_TILE)
        tile->redrawn_by = who;
    if (who != OF_PLATFORM && tile->is_platform)
        jg_redraw_platform(number, OF_TILE);
    if (who != OF_SNAKE && tile->snake)
        jg_redraw_snake(tile->snake, OF_TILE);
}

jg_redraw_all_tiles()
{
    int i;

    for (i = 1; i < jg_tile_count; i++)
        jg_redraw_tile(i, OF_TILE);
}

/* Fills the table when asked to; otherwise the x where a branch in this column ends. */
jg_get_grid_row_right_boundary(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            jg_right_boundaries[i] = (i + 1) * COLUMN_WIDTH + 2;
    } else
        return jg_right_boundaries[column];
}

jg_get_grid_row_left_boundary(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            jg_left_boundaries[i] = i * COLUMN_WIDTH - 2;
    } else
        return jg_left_boundaries[column];
}

/* Looks for a branch to jump to: to the left (0), to the right (1) or above (2); beside the player one row
 * higher (2) or lower (3). */
jg_find_adjacent_occupied_cell(direction, which_row, result)
int direction;
int which_row;
int *result;
{
    int found;
    int column;
    int row;

    found = 0;
    column = jg_player_column;
    if (direction == 1)
        column++;
    else if (direction == 0)
        column--;
    if (column < 0)
        goto invalid_row;
    if (column <= 40)
        goto select;
invalid_row:
    goto done;

select:
    if (direction == 0 || direction == 1) {
        if (which_row == 2) {
            if ((row = jg_player_row - 1) >= 0)
                if (jg_tile_map[column][row]) {
                    *result = row;
                    found = 1;
                }
        } else if (which_row == 3) {
            if ((row = jg_player_row + 1) < 3)
                if (jg_tile_map[column][row]) {
                    *result = row;
                    found = 1;
                }
        }
    } else if (direction == 2) {
        if (jg_player_row > 0) {
            if (jg_tile_map[column][jg_player_row - 1]) {
                *result = jg_player_row - 1;
                found = 1;
            }
        }
    }
done:
    return found;
}

jg_find_initial_occupied_cell(column, row)
int *column, *row;
{
    int i, j;

    for (i = 0; i < 6; i++)
        for (j = 0; j < 3; j++)
            if (jg_tile_map[i][j]) {
                *column = i;
                *row = j;
                return;
            }
}

jg_draw_platform(number)
int number;
{
    struct Tile *tile;

    tile = &jg_tiles[number];
    jg_draw_animation(&tile->animation);
}

jg_redraw_platform(number, who)
int number;
int who;
{
    struct Tile *tile;

    tile = &jg_tiles[number];
    tile->animation.draws = 2;
    if (tile->animation.redrawn_by == 0 || who == OF_PLATFORM)
        tile->animation.redrawn_by = who;
    if (who == OF_PLATFORM) {
        jg_queue_background_restore_rectangle(tile->x, tile->y - 6, 72, 32, 24);
        if (tile->neighbour)
            jg_redraw_tile(tile->neighbour, OF_TILE);
        if (tile->other_neighbour)
            jg_redraw_tile(tile->other_neighbour, OF_TILE);
    }
}

jg_platform_is_drawn(number)
int number;
{
    struct Tile *tile;

    tile = &jg_tiles[number];
    return tile->animation.draws > 0 ? 1 : 0;
}

/* A platform starts to tilt when the player steps on it and rests again when he left. */
jg_update_player_platform_attachment(number)
int number;
{
    struct Tile *platform;
    int x, y, must_be_drawn, state;

    platform = &jg_tiles[number];
    must_be_drawn = 0;
    state = platform->state;
    switch (platform->state) {
    case PLATFORM_AT_REST:
        if (PLAYER_FEET_ROW == platform->row && platform->column == jg_player_column) {
            jg_player_on_platform = 1;
            jg_ridden_platform = number;
            state = PLATFORM_TILTS;
            must_be_drawn = 1;
        }
        break;
    case PLATFORM_TILTS:
        if ((platform->column != jg_player_column && jg_player_state != JUMP) || jg_player_on_hippo) {
            state = PLATFORM_AT_REST;
            jg_player_on_platform = 0;
            jg_ridden_platform = 0;
            jg_platform_shift_x = 0;
            jg_platform_shift_y = 0;
            must_be_drawn = 1;
        } else {
            must_be_drawn = 1;
            jg_advance_animation_sequence(PLATFORM_ANIMATION, &platform->animation);
        }
        break;
    default:
        break;
    }
    if (platform->state != state) {
        platform->state = state;
        jg_start_animation_sequence(PLATFORM_ANIMATION, &platform->animation, state, platform->x, platform->y);
    }
    if (jg_full_redraw_countdown) {
        jg_redraw_platform(number, BY_CAMERA);
    } else if (must_be_drawn) {
        jg_redraw_platform(number, OF_PLATFORM);
    } else if (jg_coconut_thrower && jg_get_coconut_position(jg_coconut_thrower, &x, &y) &&
               point_inside_rectangle(platform->x, platform->y - 6, x, y, platform->x + 64, platform->y + 32)) {
        jg_redraw_platform(number, OF_PLATFORM);
    }
}

jg_release_player_from_platform(number)
int number;
{
    struct Tile *platform;

    platform = &jg_tiles[number];
    platform->state = PLATFORM_AT_REST;
    jg_player_on_platform = 0;
    jg_ridden_platform = 0;
    jg_platform_shift_x = 0;
    jg_platform_shift_y = 0;
    jg_redraw_platform(number, OF_PLATFORM);
    jg_start_animation_sequence(PLATFORM_ANIMATION, &platform->animation, PLATFORM_AT_REST, platform->x, platform->y);
}

rectangle_reaches_into_ranges(left, right, top, bottom, x1, x2, y1, y2)
int left, right, top, bottom, x1, x2, y1, y2;
{
    return (integer_within_inclusive_range(left, x1, right) || integer_within_inclusive_range(left, x2, right)) &&
        (integer_within_inclusive_range(top, y1, bottom) || integer_within_inclusive_range(top, y2, bottom)) ? 1 : 0;
}

jg_get_platform_grid_column(number)
int number;
{
    struct Tile *tile;

    tile = &jg_tiles[number];
    return tile->row;
}

/* The player stands on the slope: his height follows the tilt and his place on the platform. At the
 * steepest step he slides 5 pixels down when he stands near the low end. */
jg_follow_moving_platform(number)
int number;
{
    struct Tile *platform;
    int shift_y;
    int shift_x;

    platform = &jg_tiles[number];
    shift_y = (int)(((float)jg_player_x - (float)platform->x) * (float)platform->animation.shown->tilt / 104.0);
    shift_x = 0;
    if (platform->animation.shown->frame == 2) {
        if (PLAYER_MIDDLE_X - jg_platform_shift_x - platform->x > 45) {
            shift_y += 5;
            shift_x = -5;
        }
    }
    jg_player_y += shift_y - jg_platform_shift_y;
    jg_player_x += shift_x - jg_platform_shift_x;
    jg_platform_shift_y = shift_y;
    jg_platform_shift_x = shift_x;
}

/* "A": the map, four rows by column. "B": the branches it names. */
jg_parse_grid_and_platform_sections(text)
char *text;
{
    char *line;
    int rows;
    struct Tile *tile;
    int i;

    line = find_character(text, 'A');
    if (sscanf(line, "A %d", &rows) < 1)
        report_loader_error(231);
    NEXT_LINE(line);
    for (i = 0; i < rows; ++i) {
        if (sscanf(line, "%*d %d %d %d %d\n",
                   &jg_tile_map[i][0], &jg_tile_map[i][1], &jg_tile_map[i][2], &jg_tile_map[i][3]) == 4)
            NEXT_LINE(line);
        else
            report_loader_error(241);
    }
    line = find_character(text, 'B');
    if (sscanf(line, "B %d", &rows) < 1)
        report_loader_error(88);
    jg_tile_count = rows;
    if (jg_tile_count > 40)
        report_loader_error(89);
    NEXT_LINE(line);
    for (i = 0, tile = jg_tiles; i < rows; ++i, ++tile) {
        if (sscanf(line, "%*d %d %d %d %d %d %d %d %d %d %d %d\n",
                   &tile->column, &tile->row, &tile->x, &tile->y,
                   &tile->purpose_unknown, &tile->frame, &tile->is_platform, &tile->snake,
                   &tile->purpose_unknown_too, &tile->neighbour, &tile->other_neighbour) == 11)
            NEXT_LINE(line);
        else
            report_loader_error(89);
    }
}

/* One branch in four gets a diamond. The difficulty chooses a number here that nothing uses. */
jg_initialize_platform_map(is_first)
int is_first;
{
    int i, unused, unused_too;

    jg_tiles_need_positions = 1;
    switch (difficulty_level) {
    case 0:
        unused = 35;
        break;
    case 1:
        unused = 25;
        break;
    case 2:
        unused = 15;
        break;
    }
    for (i = 1; i < jg_tile_count; i++) {
        jg_redraw_tile(i, OF_TILE);
        if (jg_tiles[i].is_platform != 0) {
            jg_tiles[i].state = PLATFORM_AT_REST;
            jg_tiles[i].x = jg_tiles[i].column * COLUMN_WIDTH + ((((jg_tiles[i].column & 1) ^ 1) == 0) ? 4 : -8) - 1;
            jg_tiles[i].y = jg_tiles[i].row * 32 + 48;
            jg_redraw_platform(i, OF_PLATFORM);
            jg_start_animation_sequence(PLATFORM_ANIMATION, &jg_tiles[i].animation, PLATFORM_AT_REST, jg_tiles[i].x, jg_tiles[i].y);
        } else if (is_first && next_random_number() % 100 < 25)
            jg_tile_has_diamond[i] = 1;
    }
    jg_platform_shift_x = 0;
    jg_platform_shift_y = 0;
    if (is_first) {
        unused_too = jg_get_grid_row_left_boundary(1, 0);
        unused_too = jg_get_grid_row_right_boundary(1, 0);
    }
}

jg_draw_snake(number)
int number;
{
    struct Snake *snake;

    snake = &jg_snakes[number];
    jg_draw_animation(&snake->animation);
}

/* After the bite the player falls. */
jg_update_snake(number)
int number;
{
    struct Snake *snake;

    snake = &jg_snakes[number];
    snake->countdown--;
    switch (snake->state) {
    case SNAKE_WAITS:
        break;
    case SNAKE_BITES:
        jg_full_redraw_countdown = 3;
        if (jg_animation_is_at_last_step(&snake->animation)) {
            snake->state = SNAKE_WAITS;
            jg_redraw_snake(number, OF_SNAKE);
            jg_start_animation_sequence(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
            jg_player_state = FALL;
            jg_select_player_animation(FALL);
        } else {
            jg_redraw_snake(number, OF_SNAKE);
            jg_advance_animation_sequence(OF_SNAKE, &snake->animation);
        }
        break;
    }
    if (jg_full_redraw_countdown != 0)
        jg_redraw_snake(number, OF_SNAKE);
    if (snake->countdown <= 0)
        snake->countdown = 20;
}

/* A snake bites whoever comes close and throws off whoever stands on its branch. */
jg_check_snake_bite(number)
int number;
{
    struct Snake *snake;
    int is_bitten;
    int x;
    int y;

    snake = jg_snakes + number;
    is_bitten = 0;
    x = PLAYER_MIDDLE_X;
    y = jg_player_y + 16;
    if (jg_player_state == REACH_UP)
        y += 8;
    else if (jg_player_state == JUMP)
        x -= 16;
    if (snake->state != SNAKE_BITES && jg_player_state != FALL && jg_player_state != SPLASH && jg_player_state != LOST) {
        if (point_inside_rectangle(snake->x + 16, snake->y, x, y, snake->x + 48, snake->y + 56) != 0) {
            if (jg_player_on_hippo != 0) {
                jg_player_on_hippo = 0;
                jg_ridden_hippo = 0;
            }
            jg_player_state = BITTEN;
            jg_select_player_animation(jg_player_state);
            snake->state = SNAKE_BITES;
            jg_start_animation_sequence(OF_SNAKE, &snake->animation, SNAKE_BITES, snake->x, snake->y);
            play_sound(98);
            jg_full_redraw_countdown = 3;
            is_bitten = 1;
        } else if (snake->column == jg_player_column && PLAYER_FEET_ROW == snake->row &&
                   (jg_player_state == CLIMB_FROM_HIPPO || jg_player_state == WALK || jg_player_state == STAND)) {
            jg_player_state = KNOCKED;
            jg_select_player_animation(KNOCKED);
        }
    }
    return is_bitten;
}

/* The original leaves here; the compiler still wrote out the rest. */
jg_redraw_snake(number, who)
int number, who;
{
    struct Snake *snake;

    snake = &jg_snakes[number];
    snake->animation.draws = 2;
    if (!snake->animation.redrawn_by || who == OF_SNAKE)
        snake->animation.redrawn_by = who;
    return;
    if (who == OF_SNAKE) {
        if (snake->state == SNAKE_BITES)
            jg_queue_background_restore_rectangle(snake->x, snake->y, 48, 56, 8);
        if (snake->tile)
            jg_redraw_tile(snake->tile, OF_SNAKE);
        if (snake->other_tile)
            jg_redraw_tile(snake->other_tile, OF_SNAKE);
    }
}

/* "S": the snakes. */
jg_parse_snakes(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Snake *snake;

    line = find_character(text, 'S');
    sscanf(line, "S %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, " %d ", &number) < 1) {
            report_loader_error(521);
            goto next_row;
        }
        snake = &jg_snakes[number];
        if (sscanf(line, "%*d %d %d %d %d\n",
                   &snake->column, &snake->row, &snake->x, &snake->y) != 4)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(523);
    next_row:
        ;
    }
}

jg_initialize_snakes()
{
    struct Snake *snake;
    int i;

    i = 0;
    do {
        jg_snake_steps[i].sprite = jg_snake_sprite;
        ++i;
    } while (i < 6);
    jg_snake_steps[0].frame = 0;
    jg_snake_steps[1].frame = 1;
    jg_snake_steps[1].duration = 1;
    jg_snake_steps[2].frame = 2;
    jg_snake_steps[2].duration = 1;
    jg_snake_steps[3].frame = 3;
    jg_snake_steps[3].duration = 4;
    jg_snake_steps[4].frame = 2;
    jg_snake_steps[4].duration = 1;
    jg_snake_steps[5].frame = 1;
    jg_snake_steps[5].duration = 1;
    i = 1;
    do {
        snake = &jg_snakes[i];
        snake->x = snake->column * COLUMN_WIDTH;
        snake->y = snake->row * 32 + 33;
        snake->state = SNAKE_WAITS;
        snake->countdown = 20;
        jg_start_animation_sequence(OF_SNAKE, &snake->animation, SNAKE_WAITS, snake->x, snake->y);
        ++i;
    } while (i < 6);
}

/* A vine hangs straight down at first: 192 of 256 parts of a turn. */
jg_initialize_vines()
{
    struct Vine *vine;
    int i;

    i = 0;
    do {
        vine = &jg_vines[i];
        vine->x = vine->top_x;
        vine->y = vine->top_y + vine->length;
        vine->drawn_x = vine->previous_x = vine->x;
        vine->drawn_y = vine->previous_y = vine->y;
        vine->angle = 192;
        vine->pen = 8;
        vine->unused = 1;
        ++i;
    } while (i < 10);
}

/* "V": the vines. "J": which vine a player can grab from each column. */
jg_parse_vines(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Vine *vine;

    line = find_character(text, 'V');
    sscanf(line, "V %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, "%d", &number) < 1) {
            report_loader_error(888);
            goto next_vine;
        }
        vine = &jg_vines[number];
        if (sscanf(line, "%*d %d %d %d %d %d %d %d %d\n",
                   &vine->top_x, &vine->top_y, &vine->length, &vine->first_angle,
                   &vine->last_angle, &vine->turn, &vine->tile, &vine->other_tile) != 8)
            goto bad_vine;
        NEXT_LINE(line);
        goto next_vine;
    bad_vine:
        report_loader_error(890);
    next_vine:
        ;
    }
    line = find_character(text, 'J');
    sscanf(line, "J %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, "%d", &number) < 1) {
            report_loader_error(988);
            goto next_column;
        }
        if (sscanf(line, "%*d %d \n", &jg_vine_in_column[number]) != 1)
            goto bad_column;
        NEXT_LINE(line);
        goto next_column;
    bad_column:
        report_loader_error(990);
    next_column:
        ;
    }
}

jg_draw_vine(number)
int number;
{
    struct Vine *vine;

    vine = &jg_vines[number];
    *screen_foreground_pen = (char)vine->pen;
    DRAW_LINE(vine->top_x - jg_camera_x, vine->top_y, vine->x - jg_camera_x, vine->y);
    vine->previous_x = vine->drawn_x;
    vine->drawn_x = vine->x;
    vine->previous_y = vine->drawn_y;
    vine->drawn_y = vine->y;
}

/* The vine swings between its two angles; a player on it hears it turn. */
jg_swing_vine(number)
int number;
{
    struct Vine *vine;
    int width;
    int height;

    vine = &jg_vines[number];
    vine->angle += vine->turn;
    if (vine->angle > vine->last_angle) {
        vine->turn *= -1;
        if (jg_player_state == HANG && number == jg_held_vine)
            play_sound(90);
    } else {
        if (vine->angle < vine->first_angle) {
            vine->turn *= -1;
            if (jg_player_state == HANG && number == jg_held_vine)
                play_sound(93);
        }
    }
    vine->x = vine->top_x + (jg_cosine(vine->angle - 128) * vine->length) / 256;
    vine->y = vine->top_y + (jg_sine(vine->angle - 128) * vine->length) / 256;
    if (vine->top_x <= vine->previous_x) {
        width = vine->previous_x - vine->top_x;
        vine->previous_x = vine->top_x;
    } else {
        width = vine->top_x - vine->previous_x;
    }
    width += 16;
    height = vine->previous_y - vine->top_y + 1;
    jg_queue_background_restore_rectangle(vine->previous_x, vine->top_y, width, height, number + 28);
    if (vine->tile)
        jg_redraw_tile(vine->tile, OF_VINE);
    if (vine->other_tile)
        jg_redraw_tile(vine->other_tile, OF_VINE);
}

jg_get_vine_ends(number, top_x, top_y, x, y)
int number, *top_x, *top_y, *x, *y;
{
    struct Vine *vine;

    vine = &jg_vines[number];
    *top_x = vine->top_x;
    *top_y = vine->top_y;
    *x = vine->x;
    *y = vine->y;
}

jg_vine_end_is_in_cell(column, row, number)
int column, row, number;
{
    struct Vine *vine;
    int vine_column, vine_row;

    vine = &jg_vines[number];
    vine_column = vine->x / COLUMN_WIDTH;
    vine_row = (vine->y - 48) >> 5;
    return vine_column == column && vine_row == row ? 1 : 0;
}

/* The squared reach is three times as large in the easy game and twice in the middle one. */
int jg_is_near_vine_end(number, x, y, reach)
int number;
int x;
int y;
int reach;
{
    struct Vine *vine;

    vine = &jg_vines[number];
    switch (difficulty_level) {
    case 0:
        reach *= 3;
        break;
    case 1:
        reach *= 2;
        break;
    case 2:
        break;
    }
    return number > 0 && (long)reach > squared_distance_long(x, y, vine->x, vine->y);
}

jg_initialize_treasures()
{
    struct Goal *treasure;
    int i;

    for (i = 1, treasure = jg_treasures; i < 3; i++, treasure++) {
        treasure->x = treasure->column * COLUMN_WIDTH + 12;
        treasure->y = (treasure->row << 5) + 21;
        jg_redraw_treasure(i, OF_TREASURE);
    }
    jg_treasure_sprite->frame = 0;
}

jg_draw_treasure(number)
int number;
{
    struct Goal *treasure;

    treasure = &jg_treasures[number];
    if (jg_full_redraw_countdown > 0 || treasure->draws > 0) {
        jg_treasure_sprite->x = treasure->x - jg_camera_x;
        jg_treasure_sprite->y = treasure->y;
        draw_masked_sprite(jg_treasure_sprite);
        treasure->draws = jg_full_redraw_countdown ? 2 : treasure->draws - 1;
    }
}

jg_check_treasure_reached(number)
int number;
{
    struct Goal *treasure;

    treasure = &jg_treasures[number];
    if (integer_within_inclusive_range(treasure->column - 2, jg_player_column, treasure->column + 1)) {
        jg_redraw_treasure(number, OF_TREASURE);
        if (point_inside_rectangle(treasure->x, treasure->y, PLAYER_MIDDLE_X, jg_player_y + 16,
                                   treasure->x + 48, treasure->y + 30))
            jg_level_finished = 1;
    }
}

jg_redraw_treasure(number)
int number;
{
    jg_treasures[number].draws = 2;
}

/* "X": the treasure. */
jg_parse_treasures(text)
char *text;
{
    char *line;
    int i;
    int rows;
    int number;
    struct Goal *treasure;

    line = find_character(text, 'X');
    sscanf(line, "X %d", &rows);
    NEXT_LINE(line);
    for (i = 0; i < rows; i++) {
        if (sscanf(line, "%d ", &number) < 1) {
            report_loader_error(914);
            goto next_row;
        }
        treasure = &jg_treasures[number];
        if (sscanf(line, "%*d %d %d\n",
                   &treasure->column, &treasure->row) != 2)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        report_loader_error(917);
    next_row:
        ;
    }
}

/* 256 parts are a full turn. */
unsigned jg_sine(angle)
unsigned angle;
{
    return jg_sine_table[(angle >> 2) & 63];
}

unsigned jg_cosine(angle)
unsigned angle;
{
    return jg_cosine_table[(angle >> 2) & 63];
}
