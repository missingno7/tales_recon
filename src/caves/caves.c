/* Cave overlay (ov10), in original address order: a maze of 64 cells, seen from inside and on a small
 * map, with a mummy that walks it too. Readability grouping only; no claim of historical source
 * filenames or original object/TU boundaries.
 */

#include "game.h"

/* A cell of the maze is a word: the ways out of it, and what is known about it. The map is turned: the
 * way back leads up a row, the way to the front down a row.
 */
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
#define VISITED 0x10
#define FINISH 0x20
#define SLIME_PIT 0x40
#define CELLS 64
#define ROW 8

/* How the round ends, instead of a key. */
#define TORCH_IS_OUT -1
#define FELL_INTO_SLIME -2
#define CAUGHT_BY_MUMMY -3

/* The pictures of the party, by their number in the archive. */
#define PARTY_WALKS_RIGHT 10
#define PARTY_WALKS_FRONT 11
#define PARTY_WALKS_BACK 12
#define PARTY_WALKS_LEFT 13
#define PARTY_STANDS 17

/* Where the standing party looks. */
#define AHEAD 0
#define LOOKS_LEFT 2
#define LOOKS_FRONT 3
#define LOOKS_RIGHT 4
#define LOOKS_BACK 5
#define SLIPS 6

#define LONG_TORCH 14
#define HALF_TORCH 15
#define SHORT_TORCH 16

/* The two colours of the palette the torch lights. */
#define FIRST_LIGHT_COLOUR ((short *)(screen_palette_words + 54))[0]
#define SECOND_LIGHT_COLOUR ((short *)(screen_palette_words + 60))[0]

/* One of the ways out of this cell leads to a slime pit. */
#define SLIME_IS_NEAR(cell, number) \
    ((((unsigned short *)(cell - 1))[0] & SLIME_PIT) == SLIME_PIT && \
     (number & 7) && (cell->ways & WAY_LEFT) || \
     (((unsigned short *)(cell + 1))[0] & SLIME_PIT) == SLIME_PIT && \
     (number & 7) != 7 && (cell->ways & WAY_RIGHT) || \
     (((unsigned short *)(cell - ROW))[0] & SLIME_PIT) == SLIME_PIT && \
     number > 7 && (cell->ways & WAY_BACK) || \
     (((unsigned short *)(cell + ROW))[0] & SLIME_PIT) == SLIME_PIT && \
     number < 56 && (cell->ways & WAY_FRONT))

/* The place of a cell on the map, whose rows run down to the left. */
#define FIND_ON_MAP(cell) \
    x = ((56 - (cell & 248)) >> 3) + (cell & 7); \
    y = (cell >> 3) + (cell & 7)
#define ABS(value) ((value) < 0 ? -(value) : (value))

/* The same word of a cell, whole or by bytes. */
union CellWord {
    int word;
    struct { char passages; char ways; } bytes;
};

struct Cell {
    char unused;
    unsigned char ways;
};

extern int cave_cells[CELLS];
extern unsigned int cave_party_cell, cave_mummy_cell, cave_finish_cell;
extern unsigned int cave_distance_to_finish;
extern int cave_party_has_moved;
extern char cave_ending;
extern char cave_time, cave_unused_79a5;
extern int cave_time_limit, cave_short_torch_time, cave_torch_picture;
extern char cave_torch_frame, cave_last_torch_frame;
extern char cave_sprites_stay_loaded, cave_look_sprites_are_loaded;
extern char cave_scene_palette[1], launchpad_palette[1];
extern char *screen_palette_words;
extern long cave_party_light_bitmap;
extern short cave_enter_from_left_path[26], cave_leave_right_path[24], cave_enter_from_back_path[24], cave_leave_front_path[26];
extern short cave_enter_from_front_path[26], cave_leave_back_path[20], cave_enter_from_right_path[30], cave_leave_left_path[26];
extern short cave_torch_places[12], cave_torch_places_walking_right[8], cave_torch_places_walking_front[8];
extern short cave_torch_places_walking_back[8], cave_torch_places_walking_left[8];

extern struct Sprite cave_party_sprite, cave_walking_party_sprite, cave_cheering_party_sprite;
extern struct Sprite cave_party_looks_left_sprite, cave_party_looks_front_sprite, cave_party_looks_right_sprite, cave_party_looks_back_sprite;
extern struct Sprite cave_long_torch_sprite, cave_half_torch_sprite, cave_short_torch_sprite;
extern struct Sprite cave_blink_1_sprite, cave_blink_2_sprite, cave_blink_3_sprite, cave_blink_4_sprite, cave_blink_5_sprite;
extern struct Sprite cave_back_wall_sprite, cave_front_wall_sprite, cave_right_wall_sprite, cave_left_wall_sprite;
extern struct Sprite cave_large_stalagmite_sprite, cave_small_stalagmite_sprite, cave_front_crack_sprite, cave_column_sprite;
extern struct Sprite cave_carving_base_sprite, cave_carving_spirals_sprite, cave_carving_idol_sprite;
extern struct Sprite cave_slime_sprite, cave_exit_arch_sprite, cave_treasure_diamond_sprite, cave_treasure_chest_sprite;
extern struct Sprite cave_mummy_sprite, cave_eyes_in_the_dark_sprite, cave_map_cursor_sprite;
extern struct Sprite cave_party_28_sprite;
extern struct Sprite cave_escape_sprites[8];

extern int BltBitMapRastPort();

/* One round in the caves; 1 when the party finds the chest. Each move and every fifteenth pass without one
 * burn the torch down by a unit. */
cave_run(map)
int map;
{
    long main_archive;
    long cave_archive;
    int i;
    int j;
    char *maps;
    short *cell;
    long unused;
    char *text;
    char unused_1;
    char line[80];
    int action;
    char unused_2;
    char last_move;
    char unused_move;
    char has_blinked;
    unsigned int idle_passes;
    unsigned int mummy_wait;
    int mummy_last_cell;
    int dx;
    int dy;
    char mummy_has_moved;
    char unused_4;
    char mummy_patience;
    char has_bumped;
    int has_won;
    int unused_3;

    has_bumped = 0;
    has_won = 0;
    unread_scene_flag = 0;
    action = 0;
    has_blinked = 0;
    idle_passes = 0;
    mummy_wait = 0;
    mummy_last_cell = 0;
    cave_ending = 0;
    mummy_has_moved = 0;
    unused_4 = 0;
    main_archive = arc_file;
    for (i = 0; i < CELLS; i++)
        cave_cells[i] = 0;

    /* The map: eight rows of eight cells as text. */
    request_disk(2);
    arc_file = Open("DT2:cavemaps.arc", 1005L);
    arc_read_index(arc_file);
    maps = LoadIT(map, 0L);
    text = *(char **)(maps + 2);
    for (i = 0; i < CELLS; i += 8) {
        text = (char *)copy_text_line(text, line);
        sscanf(line, "%d %d %d %d %d %d %d %d", &cave_cells[i], &cave_cells[i + 1], &cave_cells[i + 2],
               &cave_cells[i + 3], &cave_cells[i + 4], &cave_cells[i + 5], &cave_cells[i + 6],
               &cave_cells[i + 7]);
    }
    free_text_block(maps);
    Close(arc_file);

    request_disk(2);
    arc_file = Open("DT2:exp.arc", 1005L);
    arc_read_index(arc_file);
    cave_archive = arc_file;
    LoadIT(17, &cave_party_sprite);
    cave_party_sprite.x = 82;
    cave_party_sprite.y = 38;
    if (cave_sprites_stay_loaded != 0) {
        LoadIT(18, &cave_party_looks_left_sprite);
        LoadIT(19, &cave_party_looks_front_sprite);
        LoadIT(20, &cave_party_looks_back_sprite);
        LoadIT(21, &cave_party_looks_right_sprite);
    }
    LoadIT(4, &cave_back_wall_sprite);
    cave_back_wall_sprite.x = 220;
    cave_back_wall_sprite.y = 40;
    LoadIT(5, &cave_front_wall_sprite);
    cave_front_wall_sprite.x = 0;
    cave_front_wall_sprite.y = 144;
    LoadIT(6, &cave_right_wall_sprite);
    cave_right_wall_sprite.x = 240;
    cave_right_wall_sprite.y = 122;
    LoadIT(3, &cave_left_wall_sprite);
    cave_left_wall_sprite.x = 40;
    cave_left_wall_sprite.y = 24;
    LoadIT(22, &cave_small_stalagmite_sprite);
    cave_small_stalagmite_sprite.x = 71;
    cave_small_stalagmite_sprite.y = 141;
    LoadIT(23, &cave_large_stalagmite_sprite);
    cave_large_stalagmite_sprite.x = 176;
    cave_large_stalagmite_sprite.y = 110;
    LoadIT(26, &cave_front_crack_sprite);
    cave_front_crack_sprite.x = 141;
    cave_front_crack_sprite.y = 3;
    LoadIT(37, &cave_map_cursor_sprite);
    cave_map_cursor_sprite.x = 112;
    cave_map_cursor_sprite.y = 137;
    LoadIT(38, &cave_blink_1_sprite);
    LoadIT(39, &cave_blink_2_sprite);
    LoadIT(40, &cave_blink_3_sprite);
    LoadIT(41, &cave_blink_4_sprite);
    LoadIT(42, &cave_blink_5_sprite);
    LoadIT(43, &cave_treasure_diamond_sprite);
    cave_blink_1_sprite.x = cave_party_sprite.x + 16;
    cave_blink_2_sprite.x = cave_party_sprite.x + 28;
    cave_blink_3_sprite.x = cave_party_sprite.x + 53;
    cave_blink_4_sprite.x = cave_party_sprite.x + 99;
    cave_blink_5_sprite.x = cave_party_sprite.x + 112;
    cave_blink_1_sprite.y = cave_party_sprite.y + 61;
    cave_blink_2_sprite.y = cave_party_sprite.y + 39;
    cave_blink_3_sprite.y = cave_party_sprite.y + 15;
    cave_blink_4_sprite.y = cave_party_sprite.y + 41;
    cave_blink_5_sprite.y = cave_party_sprite.y + 59;
    cave_treasure_diamond_sprite.x = 160;
    cave_treasure_diamond_sprite.y = 115;
    cave_party_light_bitmap = 0;
    cave_party_light_bitmap = LoadIT(47, cave_party_light_bitmap);
    LoadIT(14, &cave_long_torch_sprite);
    cave_torch_picture = LONG_TORCH;
    free_scene_sample_set();
    request_disk(2);
    load_scene_sample_set(21);
    arc_file = cave_archive;
    request_disk(2);
    arc_read_index(arc_file);
    SetRast(screen_rast_port, 0L);
    draw_masked_sprite(&cave_map_cursor_sprite);

    unused = (long)(cell = cave_cells);
    draw_cave_map(cell);
    for (i = 0; i < CELLS; i++, cell++) {
        if (*cell & FINISH)
            cave_finish_cell = i;
        else if (*cell & VISITED)
            cave_party_cell = i;
    }
    for (;;) {
        if ((cave_mummy_cell = next_random_number() & 63) != cave_party_cell)
            break;
    }
    cell = cave_cells + cave_party_cell;
    cave_party_has_moved = 1;
    last_move = 0;
    unused_move = 0;
    cave_torch_frame = 0;
    cave_time = 0;
    cave_unused_79a5 = 0;
    switch (difficulty_level) {
    case 0:
        mummy_patience = 20;
        cave_time_limit = 64;
        break;
    case 1:
        mummy_patience = 16;
        cave_time_limit = 48;
        break;
    case 2:
        mummy_patience = 7;
        cave_time_limit = 32;
        break;
    }
    cave_short_torch_time = cave_time_limit >> 2;
    play_sound(NO_SOUND);
    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    fade_palette_to_black();
    clear_input_direction_and_fire_state();

    for (;;) {
        if (cave_party_cell == cave_finish_cell)
            break;
        cave_distance_to_finish = cave_cell_manhattan_distance(cave_finish_cell, cave_party_cell);
        if (cave_party_has_moved != 0) {
            cave_time++;
            if (cave_time == (cave_time_limit >> 1) && cave_torch_picture == LONG_TORCH) {
                FREE_SPRITE(cave_long_torch_sprite);
                cave_torch_picture = HALF_TORCH;
                request_disk(2);
                LoadIT(15, &cave_half_torch_sprite);
            } else if (cave_time == (cave_time_limit - cave_short_torch_time) &&
                       cave_torch_picture == HALF_TORCH) {
                FREE_SPRITE(cave_half_torch_sprite);
                cave_torch_picture = SHORT_TORCH;
                request_disk(2);
                LoadIT(16, &cave_short_torch_sprite);
            }
            if ((*cell & SLIME_PIT) != 0)
                cave_ending = 1;
            mummy_wait++;
            fade_palette_to_black();
            request_disk(2);
            LoadIT(0, archive_image_bitmap);
            draw_cave_cell_scene(cell, 1);
            if (last_move == 0 || cave_sprites_stay_loaded != 0)
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            if (cave_time > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
            switch_display_buffer();
            draw_cave_cell_scene(cell, 0);
            if (last_move == 0 || cave_sprites_stay_loaded != 0)
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            if (cave_time > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
            switch_display_buffer();
            palette_fade_target = cave_scene_palette;
            fade_palette_to_target(cave_scene_palette);
            cave_party_has_moved = 0;
            if (cave_sprites_stay_loaded != 0) {
                if (cave_time > 1 && (*cell & VISITED) == 0 && (*cell & SLIME_PIT) == 0) {
                    draw_cave_cell_scene(cell, 0);
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    Delay(50L);
                    total_money += 50;
                    play_sound(32);
                    draw_text(132, 128, "$50", 14, 0, 0);
                    switch_display_buffer();
                    DRAW_BACKGROUND();
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                    DRAW_BACKGROUND();
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                }
            } else {
                if (last_move == 1) {
                    LoadIT(10, &cave_walking_party_sprite);
                    walk_cave_party(3, 13, cave_enter_from_left_path, PARTY_WALKS_RIGHT, cell);
                } else if (last_move == 2) {
                    LoadIT(11, &cave_walking_party_sprite);
                    walk_cave_party(0, 12, cave_enter_from_back_path, PARTY_WALKS_FRONT, cell);
                } else if (last_move == 3) {
                    LoadIT(12, &cave_walking_party_sprite);
                    walk_cave_party(0, 13, cave_enter_from_front_path, PARTY_WALKS_BACK, cell);
                } else if (last_move == 4) {
                    LoadIT(13, &cave_walking_party_sprite);
                    walk_cave_party(3, 15, cave_enter_from_right_path, PARTY_WALKS_LEFT, cell);
                }
                for (i = 0; i < 2; i++) {
                    DRAW_BACKGROUND();
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                }
            }
            *cell = *cell | VISITED;
            if ((*cell & SLIME_PIT) == SLIME_PIT) {
                action = FELL_INTO_SLIME;
                break;
            }
            if (cave_time >= cave_time_limit) {
                action = TORCH_IS_OUT;
                break;
            }
            if (cave_sprites_stay_loaded == 0) {
                request_disk(2);
                if (*cell & WAY_LEFT) {
                    LoadIT(18, &cave_party_looks_left_sprite);
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                    cave_look_sprites_are_loaded |= 1;
                }
                if (*cell & WAY_FRONT) {
                    LoadIT(19, &cave_party_looks_front_sprite);
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                    cave_look_sprites_are_loaded |= 1;
                }
                if (*cell & WAY_BACK) {
                    LoadIT(20, &cave_party_looks_back_sprite);
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                    cave_look_sprites_are_loaded |= 1;
                }
                if (*cell & WAY_RIGHT) {
                    LoadIT(21, &cave_party_looks_right_sprite);
                    draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                    switch_display_buffer();
                    cave_look_sprites_are_loaded |= 1;
                }
                play_sound(BUTTON_SOUND);
            }
            clear_input_direction_and_fire_state();
        }
        action = 0;
        action = poll_controller_and_keyboard_input();

        if ((action & 31) == UP || (action & 31) == UP_RIGHT) {
            if (*cell & WAY_BACK) {
                draw_cave_party(&cave_party_looks_back_sprite, PARTY_STANDS, LOOKS_BACK);
                has_bumped = 0;
            } else {
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    play_sound(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == RIGHT || (action & 31) == DOWN_RIGHT) {
            if (*cell & WAY_RIGHT) {
                draw_cave_party(&cave_party_looks_right_sprite, PARTY_STANDS, LOOKS_RIGHT);
                has_bumped = 0;
            } else {
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    play_sound(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == LEFT || (action & 31) == UP_LEFT) {
            if (*cell & WAY_LEFT) {
                draw_cave_party(&cave_party_looks_left_sprite, PARTY_STANDS, LOOKS_LEFT);
                has_bumped = 0;
            } else {
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    play_sound(70);
                    has_bumped = 1;
                }
            }
        } else if ((action & 31) == DOWN || (action & 31) == DOWN_LEFT) {
            if (*cell & WAY_FRONT) {
                draw_cave_party(&cave_party_looks_front_sprite, PARTY_STANDS, LOOKS_FRONT);
                has_bumped = 0;
            } else {
                draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
                if (has_bumped == 0) {
                    play_sound(70);
                    has_bumped = 1;
                }
            }
        } else {
            draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            has_bumped = 0;
            if ((next_random_number() & 255) > 230 && has_blinked == 0) {
                has_blinked = next_random_number() % 5;
                if (has_blinked == 0)
                    draw_masked_sprite(&cave_blink_1_sprite);
                else if (has_blinked == 1)
                    draw_masked_sprite(&cave_blink_2_sprite);
                else if (has_blinked == 2)
                    draw_masked_sprite(&cave_blink_3_sprite);
                else if (has_blinked == 3)
                    draw_masked_sprite(&cave_blink_4_sprite);
                else
                    draw_masked_sprite(&cave_blink_5_sprite);
                has_blinked = 1;
            } else {
                has_blinked = 0;
            }
            if (idle_passes > 14) {
                cave_time++;
                idle_passes = 0;
                if (cave_time == (cave_time_limit >> 1) && cave_torch_picture == LONG_TORCH) {
                    FREE_SPRITE(cave_long_torch_sprite);
                    cave_torch_picture = HALF_TORCH;
                    request_disk(2);
                    LoadIT(15, &cave_half_torch_sprite);
                } else if (cave_time == (cave_time_limit - cave_short_torch_time) &&
                           cave_torch_picture == HALF_TORCH) {
                    FREE_SPRITE(cave_half_torch_sprite);
                    cave_torch_picture = SHORT_TORCH;
                    request_disk(2);
                    LoadIT(16, &cave_short_torch_sprite);
                }
                if (cave_time >= cave_time_limit) {
                    action = TORCH_IS_OUT;
                    break;
                }
            }
        }

        mummy_has_moved = 0;
        if (mummy_wait++ > mummy_patience) {
            if ((cave_party_cell - ROW == cave_mummy_cell && (cave_cells[cave_mummy_cell] & WAY_FRONT)) ||
                (cave_party_cell - 1 == cave_mummy_cell && (cave_cells[cave_mummy_cell] & WAY_RIGHT)) ||
                (cave_party_cell + 1 == cave_mummy_cell && (cave_cells[cave_mummy_cell] & WAY_LEFT)) ||
                (cave_party_cell + ROW == cave_mummy_cell && (cave_cells[cave_mummy_cell] & WAY_BACK)) ||
                (cave_party_cell - ROW == cave_mummy_cell && (cave_cells[cave_mummy_cell] & WAY_LEFT)) ||
                cave_mummy_cell == cave_party_cell) {
                if (cave_party_cell + 1 == cave_mummy_cell || cave_mummy_cell == cave_party_cell)
                    cave_mummy_cell = cave_party_cell - ROW;
                else if (cave_party_cell + ROW == cave_mummy_cell)
                    cave_mummy_cell = cave_party_cell - 1;
                cave_ending = 1;
                action = CAUGHT_BY_MUMMY;
                break;
            }
            if ((unsigned int)cave_distance_to_finish <= 6) {
                dx = cave_column_delta();
                dy = cave_row_delta();
                if (dy == 0) {
                    if (dx < 0)
                        mummy_wait = 0;
                    else if (dx > 0)
                        mummy_wait = 1;
                } else if (dy < 0) {
                    mummy_wait = 2;
                } else if (dy > 0) {
                    mummy_wait = 3;
                }
            } else {
                mummy_wait = next_random_number() & 3;
            }
            switch (mummy_wait) {
            case 0:
                if (cave_mummy_cell > 0 && (cave_mummy_cell & 7) != 0 &&
                    mummy_last_cell + 1 != cave_mummy_cell) {
                    if (cave_party_cell + 1 == cave_mummy_cell &&
                        (cave_cells[cave_mummy_cell] & WAY_LEFT) == 0)
                        ;
                    else {
                        mummy_last_cell = cave_mummy_cell;
                        cave_mummy_cell--;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 1:
                if (cave_mummy_cell + 1 <= 63 && (cave_mummy_cell & 7) != 7 &&
                    cave_mummy_cell + 1 != mummy_last_cell) {
                    if (cave_party_cell == cave_mummy_cell + 1 &&
                        (cave_cells[cave_mummy_cell] & WAY_RIGHT) == 0)
                        ;
                    else {
                        mummy_last_cell = cave_mummy_cell;
                        cave_mummy_cell++;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 2:
                if (cave_mummy_cell >= 8 && mummy_last_cell + 8 != cave_mummy_cell) {
                    if (cave_party_cell + ROW == cave_mummy_cell &&
                        (cave_cells[cave_mummy_cell] & WAY_BACK) == 0)
                        ;
                    else {
                        mummy_last_cell = cave_mummy_cell;
                        cave_mummy_cell -= ROW;
                        mummy_has_moved = 1;
                    }
                }
                break;
            case 3:
                if (cave_mummy_cell + ROW <= 63 && mummy_last_cell != cave_mummy_cell + ROW) {
                    if (cave_party_cell == cave_mummy_cell + ROW &&
                        (cave_cells[cave_mummy_cell] & WAY_FRONT) == 0)
                        ;
                    else {
                        mummy_last_cell = cave_mummy_cell;
                        cave_mummy_cell += ROW;
                        mummy_has_moved = 1;
                    }
                }
                break;
            }
            mummy_wait = 0;
            if (mummy_has_moved != 0) {
                play_sound(82);
                mummy_has_moved = 0;
            }
        }
        if (idle_passes++ > 60000)
            idle_passes = 0;
        switch_display_buffer();
        if ((action & FIRE) && ((action & 31) == UP || (action & 31) == UP_RIGHT)) {
            if (*cell & WAY_BACK) {
                request_disk(2);
                play_sound(BUTTON_SOUND);
                free_cave_look_sprites(cell);
                cell -= ROW;
                cave_party_cell -= ROW;
                last_move = 3;
                cave_party_has_moved = 1;
                mummy_wait++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(12, &cave_walking_party_sprite);
                    unused_move = last_move;
                    walk_cave_party(0, 10, cave_leave_back_path, PARTY_WALKS_BACK, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == DOWN || (action & 31) == DOWN_LEFT)) {
            if (*cell & WAY_FRONT) {
                play_sound(BUTTON_SOUND);
                free_cave_look_sprites(cell);
                cell += ROW;
                cave_party_cell += ROW;
                cave_party_has_moved = 1;
                last_move = 2;
                mummy_wait++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(11, &cave_walking_party_sprite);
                    unused_move = last_move;
                    walk_cave_party(0, 13, cave_leave_front_path, PARTY_WALKS_FRONT, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == RIGHT || (action & 31) == DOWN_RIGHT)) {
            if (*cell & WAY_RIGHT) {
                play_sound(BUTTON_SOUND);
                free_cave_look_sprites(cell);
                cell += 1;
                cave_party_cell += 1;
                cave_party_has_moved = 1;
                last_move = 1;
                mummy_wait++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(10, &cave_walking_party_sprite);
                    unused_move = last_move;
                    walk_cave_party(1, 12, cave_leave_right_path, PARTY_WALKS_RIGHT, cell);
                }
            }
        } else if ((action & FIRE) && ((action & 31) == LEFT || (action & 31) == UP_LEFT)) {
            if (*cell & WAY_LEFT) {
                play_sound(BUTTON_SOUND);
                free_cave_look_sprites(cell);
                cell -= 1;
                cave_party_cell -= 1;
                cave_party_has_moved = 1;
                last_move = 4;
                mummy_wait++;
                if (cave_sprites_stay_loaded == 0) {
                    request_disk(2);
                    LoadIT(13, &cave_walking_party_sprite);
                    unused_move = last_move;
                    walk_cave_party(2, 13, cave_leave_left_path, PARTY_WALKS_LEFT, cell);
                }
            }
        }
        action = 0;
    }

    if (action == TORCH_IS_OUT) {
        FREE_SPRITE(cave_back_wall_sprite);
        FREE_SPRITE(cave_front_wall_sprite);
        FREE_SPRITE(cave_left_wall_sprite);
        FREE_SPRITE(cave_right_wall_sprite);
        has_won = 0;
        show_cave_darkness();
        free_bitmap(cave_party_light_bitmap);
        free_cave_look_sprites(cell);
    } else if (action == CAUGHT_BY_MUMMY) {
        FREE_SPRITE(cave_back_wall_sprite);
        FREE_SPRITE(cave_front_wall_sprite);
        FREE_SPRITE(cave_left_wall_sprite);
        FREE_SPRITE(cave_right_wall_sprite);
        has_won = 0;
        request_disk(2);
        LoadIT(46, &cave_mummy_sprite);
        draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
        cave_mummy_sprite.x = 102;
        cave_mummy_sprite.y = 200 - cave_mummy_sprite.frame_rows;
        LoadIT(29, &cave_escape_sprites[0]);
        draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
        cave_escape_sprites[0].x = 76;
        cave_escape_sprites[0].y = 43;
        draw_masked_sprite(&cave_mummy_sprite);
        play_sound(83);
        switch_display_buffer();
        LoadIT(30, &cave_escape_sprites[1]);
        draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
        cave_escape_sprites[1].x = 70;
        cave_escape_sprites[1].y = 43;
        draw_masked_sprite(&cave_mummy_sprite);
        switch_display_buffer();
        DRAW_BACKGROUND();
        draw_masked_sprite(&cave_mummy_sprite);
        KEEP_SCREEN_AS_BACKGROUND();
        for (i = 0; i < 16; i++) {
            BltBitMap(archive_image_bitmap, 64L, 5L, active_screen_bitmap, 64L, 5L, 176L, 195L, 192L, 255L,
                      0L);
            draw_masked_sprite(cave_escape_sprites + (i & 1));
            draw_masked_sprite(&cave_mummy_sprite);
            switch_display_buffer();
        }
        FREE_SPRITE(cave_escape_sprites[1]);
        FREE_SPRITE(cave_escape_sprites[0]);
        FREE_SPRITE(cave_mummy_sprite);
        free_cave_look_sprites(cell);
        free_bitmap(cave_party_light_bitmap);
        fade_palette_to_black();
        WAIT_FOR_SOUND();
    } else if (action == FELL_INTO_SLIME) {
        FREE_SPRITE(cave_back_wall_sprite);
        FREE_SPRITE(cave_front_wall_sprite);
        FREE_SPRITE(cave_left_wall_sprite);
        FREE_SPRITE(cave_right_wall_sprite);
        has_won = 0;
        request_disk(2);
        LoadIT(28, &cave_party_28_sprite);
        for (i = 0; i < 2; i++) {
            DRAW_BACKGROUND();
            draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
            switch_display_buffer();
        }
        LoadIT(29, &cave_escape_sprites[0]);
        cave_escape_sprites[0].x = 76;
        cave_escape_sprites[0].y = 43;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        LoadIT(30, &cave_escape_sprites[1]);
        cave_escape_sprites[1].x = 70;
        cave_escape_sprites[1].y = 43;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        LoadIT(31, &cave_escape_sprites[2]);
        cave_escape_sprites[2].x = 88;
        cave_escape_sprites[2].y = 43;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        LoadIT(32, &cave_escape_sprites[3]);
        cave_escape_sprites[3].x = 90;
        cave_escape_sprites[3].y = 43;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        LoadIT(33, &cave_escape_sprites[4]);
        cave_escape_sprites[4].x = 88;
        cave_escape_sprites[4].y = 64;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        LoadIT(34, &cave_escape_sprites[5]);
        cave_escape_sprites[5].x = 70;
        cave_escape_sprites[5].y = 73;
        draw_cave_party(&cave_party_28_sprite, PARTY_STANDS, SLIPS);
        switch_display_buffer();
        FREE_SPRITE(cave_party_28_sprite);
        free_bitmap(cave_party_light_bitmap);
        LoadIT(35, &cave_escape_sprites[6]);
        cave_escape_sprites[6].x = 61;
        cave_escape_sprites[6].y = 54;
        LoadIT(36, &cave_escape_sprites[7]);
        cave_escape_sprites[7].x = 70;
        cave_escape_sprites[7].y = 42;
        play_sound(NO_SOUND);
        for (i = 0; i < 2; i++) {
            DRAW_BACKGROUND();
            draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            switch_display_buffer();
        }
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(22);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(72);
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 3; i++) {
                if (j == 0)
                    DRAW_BACKGROUND();
                else
                    BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L,
                              192L, 255L, 0L);
                draw_masked_sprite(cave_escape_sprites + i);
                switch_display_buffer();
            }
            if (j == 0)
                DRAW_BACKGROUND();
            else
                BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L, 192L,
                          255L, 0L);
            draw_masked_sprite(&cave_escape_sprites[1]);
            switch_display_buffer();
        }
        for (i = 0; i < 3; i++) {
            BltBitMap(archive_image_bitmap, 64L, 40L, active_screen_bitmap, 64L, 40L, 176L, 160L, 192L, 255L,
                      0L);
            draw_masked_sprite(cave_escape_sprites + i);
            switch_display_buffer();
        }
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(40);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(71);
        for (i = 3; i < 8; i++) {
            BltBitMap(archive_image_bitmap, 64L, 10L, active_screen_bitmap, 64L, 10L, 176L, 190L, 192L, 255L,
                      0L);
            draw_masked_sprite(cave_escape_sprites + i);
            switch_display_buffer();
            Delay(1L);
        }
        DRAW_BACKGROUND();
        switch_display_buffer();
        for (i = 0; i < 8; i++)
            FREE_SPRITE(cave_escape_sprites[i]);
        WAIT_FOR_SOUND();
    } else {
        cave_ending = 1;
        free_cave_look_sprites(cell);
        request_disk(2);
        LoadIT(44, &cave_cheering_party_sprite);
        LoadIT(45, &cave_treasure_chest_sprite);
        cave_treasure_chest_sprite.x = 96;
        cave_treasure_chest_sprite.y = 94;
        fade_palette_to_black();
        LoadIT(0, archive_image_bitmap);
        draw_cave_cell_scene(cell, 0);
        draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
        draw_masked_sprite(&cave_treasure_chest_sprite);
        draw_masked_sprite(&cave_small_stalagmite_sprite);
        switch_display_buffer();
        palette_fade_target = cave_scene_palette;
        fade_palette_to_target(cave_scene_palette);
        draw_cave_cell_scene(cell, 0);
        draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
        draw_masked_sprite(&cave_treasure_chest_sprite);
        draw_masked_sprite(&cave_small_stalagmite_sprite);
        switch_display_buffer();
        for (i = 0; i < 3; i++) {
            DRAW_BACKGROUND();
            draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            draw_masked_sprite(&cave_treasure_chest_sprite);
            draw_masked_sprite(&cave_small_stalagmite_sprite);
            switch_display_buffer();
        }
        cave_ending = 2;
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(24);
        request_disk(2);
        arc_read_index(arc_file);
        play_sound(73);
        for (i = 0; i < 10; i++) {
            DRAW_BACKGROUND();
            draw_cave_party(&cave_cheering_party_sprite, PARTY_STANDS, AHEAD);
            draw_masked_sprite(&cave_treasure_chest_sprite);
            draw_masked_sprite(&cave_small_stalagmite_sprite);
            switch_display_buffer();
        }
        FREE_SPRITE(cave_cheering_party_sprite);
        FREE_SPRITE(cave_treasure_chest_sprite);
        FREE_SPRITE(cave_back_wall_sprite);
        FREE_SPRITE(cave_front_wall_sprite);
        FREE_SPRITE(cave_left_wall_sprite);
        FREE_SPRITE(cave_right_wall_sprite);
        has_won = 1;
        WAIT_FOR_SOUND();
        free_scene_sample_set();
        free_bitmap(cave_party_light_bitmap);
    }

    play_sound(NO_SOUND);
    switch (cave_torch_picture) {
    case LONG_TORCH:
        FREE_SPRITE(cave_long_torch_sprite);
        break;
    case HALF_TORCH:
        FREE_SPRITE(cave_half_torch_sprite);
        break;
    case SHORT_TORCH:
        FREE_SPRITE(cave_short_torch_sprite);
        break;
    }
    FREE_SPRITE(cave_small_stalagmite_sprite);
    FREE_SPRITE(cave_large_stalagmite_sprite);
    FREE_SPRITE(cave_party_sprite);
    if (cave_sprites_stay_loaded != 0) {
        FREE_SPRITE(cave_party_looks_left_sprite);
        FREE_SPRITE(cave_party_looks_front_sprite);
        FREE_SPRITE(cave_party_looks_right_sprite);
        FREE_SPRITE(cave_party_looks_back_sprite);
    }
    FREE_SPRITE(cave_front_crack_sprite);
    FREE_SPRITE(cave_blink_1_sprite);
    FREE_SPRITE(cave_blink_2_sprite);
    FREE_SPRITE(cave_blink_3_sprite);
    FREE_SPRITE(cave_blink_4_sprite);
    FREE_SPRITE(cave_blink_5_sprite);
    FREE_SPRITE(cave_map_cursor_sprite);
    FREE_SPRITE(cave_treasure_diamond_sprite);
    Close(arc_file);
    arc_file = main_archive;
    arc_read_index(arc_file);
    fade_palette_to_black();
    free_scene_sample_set();
    if (has_won == 0) {
        request_disk(1);
        arc_read_index(arc_file);
        fade_palette_to_black();
        LoadIT(34, archive_image_bitmap);
        DRAW_BACKGROUND();
        draw_text(176, 60, "Launchpad McQuack", 1, 0);
        draw_text(188, 76, "saves the day!", 1, 0);
        switch_display_buffer();
        palette_fade_target = launchpad_palette;
        fade_palette_to_target(launchpad_palette);
        if (wait_for_fire_input(20) != 0)
            play_sound(BUTTON_SOUND);
        free_scene_sample_set();
    }
    return has_won;
}

/* The nearer the finish, the higher the echo. */
play_cave_echo(distance)
int distance;
{
    if (distance < 2)
        play_sound(81);
    else if (distance < 4)
        play_sound(80);
    else if (distance < 6)
        play_sound(79);
    else
        play_sound(78);
}

/* A cell of the map: a square, with a dot at the corner of each way out. */
draw_cave_map_cell(x, y, cell, has_ways)
int x, y;
struct Cell *cell;
int has_ways;
{
    char i, j;

    for (i = 0; i <= 2; ++i)
        for (j = 0; j <= 2; ++j) {
            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
            WritePixel(screen_rast_port, (long)(x + j), (long)(y + i));
        }
    if (has_ways) {
        *screen_foreground_pen = 3;
        if (cell->ways & 8) {
            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
            WritePixel(screen_rast_port, (long)(x + 3), (long)(y - 1));
        }
        if (cell->ways & 4) {
            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
            WritePixel(screen_rast_port, (long)(x - 1), (long)(y + 3));
        }
        if (cell->ways & 2) {
            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
            WritePixel(screen_rast_port, (long)(x + 3), (long)(y + 3));
        }
        if (cell->ways & 1) {
            SetAPen(screen_rast_port, (long)*screen_foreground_pen);
            WritePixel(screen_rast_port, (long)(x - 1), (long)(y - 1));
        }
    }
}

/* In the easy game the whole map is shown, otherwise the visited cells. The picture is kept in the bitmap of
 * the cursor sprite. */
draw_cave_map(cell)
struct Cell *cell;
{
    unsigned i, x, y;
    int to_pixels;

    to_pixels = 3;
    i = 0;
    do {
        FIND_ON_MAP(i);
        if (!difficulty_level || (cell->ways & VISITED)) {
            if (SLIME_IS_NEAR(cell, i))
                *screen_foreground_pen = 12;
            else
                *screen_foreground_pen = 3;
            draw_cave_map_cell(x * 4 + 115, y * 4 + 139, cell, 1);
        }
        ++i;
        ++cell;
    } while (i < CELLS);
    BltBitMap(active_screen_bitmap, (long)cave_map_cursor_sprite.x, (long)cave_map_cursor_sprite.y,
              &cave_map_cursor_sprite.bitmap_bytes_per_row, 0L, 0L,
              (long)(cave_map_cursor_sprite.frame_bytes_per_row << to_pixels),
              (long)cave_map_cursor_sprite.frame_rows, 192L, 255L, 0L);
}

/* The map with the party, the finish (not in the hard game) and the mummy. The colour of the cell the party
 * stands on is chosen by the ways of the first cell: the original does not add the number of the cell there. */
draw_cave_actors(cell)
struct Cell *cell;
{
    int unused;
    unsigned x, y;
    int to_pixels;

    to_pixels = 3;
    draw_masked_sprite(&cave_map_cursor_sprite);
    if (difficulty_level) {
        FIND_ON_MAP(cave_party_cell);
        if (SLIME_IS_NEAR(cell, cave_party_cell))
            *screen_foreground_pen = 12;
        else
            *screen_foreground_pen = 3;
        draw_cave_map_cell(x * 4 + 115, y * 4 + 139, cell + cave_party_cell, 1);
        BltBitMap(active_screen_bitmap, (long)cave_map_cursor_sprite.x, (long)cave_map_cursor_sprite.y,
                  &cave_map_cursor_sprite.bitmap_bytes_per_row, 0L, 0L,
                  (long)(cave_map_cursor_sprite.frame_bytes_per_row << to_pixels),
                  (long)cave_map_cursor_sprite.frame_rows, 192L, 255L, 0L);
    }
    FIND_ON_MAP(cave_party_cell);
    *screen_foreground_pen = 22;
    draw_cave_map_cell(x * 4 + 115, y * 4 + 139, cell + cave_party_cell, 1);
    if (difficulty_level != 2) {
        FIND_ON_MAP(cave_finish_cell);
        *screen_foreground_pen = 14;
        draw_cave_map_cell(x * 4 + 115, y * 4 + 139, cell + cave_finish_cell, 1);
    }
    FIND_ON_MAP(cave_mummy_cell);
    *screen_foreground_pen = 8;
    draw_cave_map_cell(x * 4 + 115, y * 4 + 139, cell + cave_mummy_cell, 0);
}

free_cave_look_sprites(cell)
struct Cell *cell;
{
    if (!cave_sprites_stay_loaded && cave_look_sprites_are_loaded) {
        cave_look_sprites_are_loaded = 0;
        if (cell->ways & WAY_LEFT)
            FREE_SPRITE(cave_party_looks_left_sprite);
        if (cell->ways & WAY_FRONT)
            FREE_SPRITE(cave_party_looks_front_sprite);
        if (cell->ways & WAY_RIGHT)
            FREE_SPRITE(cave_party_looks_right_sprite);
        if (cell->ways & WAY_BACK)
            FREE_SPRITE(cave_party_looks_back_sprite);
    }
}

/* Draws the party with the light of the torch around it and the torch in its hand. The flicker is two colours
 * of the palette and one of four pictures. */
void draw_cave_party(party, picture, frame)
struct Sprite *party;
int picture, frame;
{
    short *torch_places;
    int direction, x, y, width, height;

    if (picture == PARTY_STANDS) {
        party->x = 82;
        party->y = 38;
        if (cave_ending == 2) {
            party->x = 83;
            party->y = 47;
        }
        if (frame == SLIPS) {
            party->x = 85;
            party->y = 48;
        }
        torch_places = cave_torch_places;
        x = party->x - 30;
        y = party->y - 30;
        width = 180;
        height = 160;
    } else if (picture == PARTY_WALKS_RIGHT) {
        torch_places = cave_torch_places_walking_right;
        x = party->x - 32;
        y = party->y - 38;
        width = 180;
        height = 158;
    } else if (picture == PARTY_WALKS_FRONT) {
        torch_places = cave_torch_places_walking_front;
        x = party->x;
        y = party->y - 38;
        width = 180;
        height = 180;
    } else if (picture == PARTY_WALKS_LEFT) {
        torch_places = cave_torch_places_walking_left;
        x = party->x;
        y = party->y - 40;
        width = 180;
        height = 170;
    } else {
        torch_places = cave_torch_places_walking_back;
        x = party->x - 40;
        y = party->y - 18;
        width = 190;
        height = 158;
    }

    if (x < 0)
        x = 0;
    else if (x > 320)
        x = 320;
    if (y < 0)
        y = 0;
    else if (y > 200)
        y = 200;

    DRAW_BACKGROUND();

    direction = frame;
    BltBitMapRastPort(cave_party_light_bitmap, 0L, 0L, screen_rast_port,
                      (long)(torch_places[direction * 2] + party->x - 72),
                      (long)(torch_places[direction * 2 + 1] + party->y - 64), 144L, 135L, 238L);

    if (cave_party_has_moved == 0) {
        switch (cave_torch_frame) {
        case 0:
            FIRST_LIGHT_COLOUR = 0x832;
            SECOND_LIGHT_COLOUR = 0xb20;
            break;
        case 1:
            FIRST_LIGHT_COLOUR = 0x842;
            SECOND_LIGHT_COLOUR = 0xb30;
            break;
        case 2:
            FIRST_LIGHT_COLOUR = 0x943;
            SECOND_LIGHT_COLOUR = 0xa30;
            break;
        case 3:
            FIRST_LIGHT_COLOUR = 0x843;
            SECOND_LIGHT_COLOUR = 0xa20;
            break;
        }
        copy_palette_to_copper_lists();
    }

    if ((picture == PARTY_STANDS && direction != LOOKS_BACK && direction != SLIPS) ||
        picture == PARTY_WALKS_FRONT)
        draw_masked_sprite(party);

    if (cave_time < (cave_time_limit >> 1)) {
        cave_long_torch_sprite.frame = cave_torch_frame;
        cave_long_torch_sprite.x = torch_places[direction * 2] + party->x - 15;
        cave_long_torch_sprite.y = torch_places[direction * 2 + 1] + party->y - 64;
        if (cave_ending == 2) {
            cave_long_torch_sprite.x = torch_places[direction * 2] + 67;
            cave_long_torch_sprite.y = torch_places[direction * 2 + 1] - 26;
        }
        draw_masked_sprite(&cave_long_torch_sprite);
    } else if (cave_time < cave_time_limit - cave_short_torch_time) {
        cave_half_torch_sprite.frame = cave_torch_frame;
        cave_half_torch_sprite.x = torch_places[direction * 2] + party->x - 11;
        cave_half_torch_sprite.y = torch_places[direction * 2 + 1] + party->y - 51;
        if (cave_ending == 2) {
            cave_half_torch_sprite.x = torch_places[direction * 2] + 71;
            cave_half_torch_sprite.y = torch_places[direction * 2 + 1] - 13;
        }
        draw_masked_sprite(&cave_half_torch_sprite);
    } else {
        cave_short_torch_sprite.frame = cave_torch_frame;
        cave_short_torch_sprite.x = torch_places[direction * 2] + party->x - 6;
        cave_short_torch_sprite.y = torch_places[direction * 2 + 1] + party->y - 42;
        if (cave_ending == 2) {
            cave_short_torch_sprite.x = torch_places[direction * 2] + 76;
            cave_short_torch_sprite.y = torch_places[direction * 2 + 1] - 4;
        }
        draw_masked_sprite(&cave_short_torch_sprite);
    }

    if (picture != PARTY_WALKS_FRONT &&
        (picture != PARTY_STANDS ||
         (picture == PARTY_STANDS && (direction == LOOKS_BACK || direction == SLIPS))))
        draw_masked_sprite(party);
    draw_masked_sprite(&cave_front_crack_sprite);
    draw_masked_sprite(&cave_small_stalagmite_sprite);
    draw_masked_sprite(&cave_large_stalagmite_sprite);

    if (picture == PARTY_STANDS && cave_ending == 0)
        draw_cave_actors(cave_cells);

    cave_torch_frame = next_random_number() & 3;
    if (cave_last_torch_frame == cave_torch_frame) {
        cave_torch_frame++;
        if (cave_torch_frame > 3)
            cave_torch_frame = 0;
    }
    cave_last_torch_frame = cave_torch_frame;
}

cave_column_delta()
{
    int delta;

    delta = (cave_party_cell & 7) - (cave_mummy_cell & 7);
    return delta;
}

cave_row_delta()
{
    int delta;

    delta = (cave_party_cell >> 3) - (cave_mummy_cell >> 3);
    return delta;
}

cave_cell_manhattan_distance(cell, other_cell)
int cell, other_cell;
{
    int rows, columns;

    rows = ABS((cell >> 3) - (other_cell >> 3));
    columns = ABS((cell & 7) - (other_cell & 7));
    return rows + columns;
}

/* Nobody calls this. It would turn the party to the cell the mummy is in. */
look_at_cave_mummy()
{
    if (cave_party_cell - ROW == cave_mummy_cell && ((char)cave_cells[cave_party_cell] & WAY_BACK))
        draw_cave_party(&cave_party_looks_back_sprite, PARTY_STANDS, LOOKS_BACK);
    else if (cave_party_cell - 1 == cave_mummy_cell && ((char)cave_cells[cave_party_cell] & WAY_LEFT))
        draw_cave_party(&cave_party_looks_left_sprite, PARTY_STANDS, LOOKS_LEFT);
    else if (cave_party_cell - ROW == cave_mummy_cell)
        draw_cave_party(&cave_party_looks_right_sprite, PARTY_STANDS, LOOKS_RIGHT);
    else
        draw_cave_party(&cave_party_looks_front_sprite, PARTY_STANDS, LOOKS_FRONT);
}

/* The party walks a path into or out of a cell. A new cell without slime has a diamond worth 50 dollars, paid
 * when the party has come in. */
walk_cave_party(start, count, path, picture, cell)
int start, count;
short *path;
int picture;
struct Cell *cell;
{
    int i, frame;
    char has_column;

    if (cave_sprites_stay_loaded)
        return;
    has_column = 0;
    frame = start;
    request_disk(2);
    if (path == cave_enter_from_left_path || path == cave_leave_left_path) {
        has_column = 1;
        LoadIT(24, &cave_column_sprite);
        cave_column_sprite.x = 0;
        cave_column_sprite.y = 0;
    } else if (path == cave_enter_from_back_path || path == cave_leave_back_path) {
        has_column = 1;
        LoadIT(25, &cave_column_sprite);
        cave_column_sprite.x = 240;
        cave_column_sprite.y = 0;
    }
    for (i = 0; i < count; i++, frame++) {
        if (frame > 3)
            frame = 0;
        cave_walking_party_sprite.frame = frame;
        cave_walking_party_sprite.x = path[2 * i];
        cave_walking_party_sprite.y = path[2 * i + 1];
        draw_cave_party(&cave_walking_party_sprite, picture, frame);
        if (path == cave_enter_from_left_path || path == cave_enter_from_back_path ||
            path == cave_enter_from_front_path || path == cave_enter_from_right_path) {
            if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT) && i < 8)
                draw_masked_sprite(&cave_treasure_diamond_sprite);
        }
        if (has_column)
            draw_masked_sprite(&cave_column_sprite);
        switch_display_buffer();
    }
    if (has_column)
        FREE_SPRITE(cave_column_sprite);
    if (path != cave_leave_right_path && path != cave_leave_front_path && path != cave_leave_back_path &&
        path != cave_leave_left_path) {
        if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT)) {
            total_money += 50;
            play_sound(32);
        }
        for (i = 0; i < 4; i++) {
            DRAW_BACKGROUND();
            draw_cave_party(&cave_party_sprite, PARTY_STANDS, AHEAD);
            if (!(cell->ways & VISITED) && !(cell->ways & SLIME_PIT))
                draw_text(132, 128, "$50", 14, 0, 0);
            switch_display_buffer();
        }
    } else {
        DRAW_BACKGROUND();
        switch_display_buffer();
    }
    FREE_SPRITE(cave_walking_party_sprite);
}

/* The cell from inside: its closed walls, the way out, a carving that tells how near the finish is, or slime on
 * the wall next to a slime pit. The result becomes the background. */
void draw_cave_cell_scene(cell, has_sound)
char *cell;
char has_sound;
{
    DRAW_BACKGROUND();
    draw_cave_closed_walls(cell);
    request_disk(2);

    if ((*((unsigned short *)cell) & SLIME_PIT) == SLIME_PIT) {
        LoadIT(2, &cave_exit_arch_sprite);
        cave_exit_arch_sprite.x = 26;
        cave_exit_arch_sprite.y = 92;
        draw_masked_sprite(&cave_exit_arch_sprite);
        FREE_SPRITE(cave_exit_arch_sprite);
    }

    if (cave_distance_to_finish < 2) {
        LoadIT(9, &cave_carving_idol_sprite);
        cave_carving_idol_sprite.x = 104;
        cave_carving_idol_sprite.y = 8;
        draw_masked_sprite(&cave_carving_idol_sprite);
        FREE_SPRITE(cave_carving_idol_sprite);
    } else if (cave_distance_to_finish < 4) {
        LoadIT(8, &cave_carving_spirals_sprite);
        cave_carving_spirals_sprite.x = 104;
        cave_carving_spirals_sprite.y = 8;
        draw_masked_sprite(&cave_carving_spirals_sprite);
        FREE_SPRITE(cave_carving_spirals_sprite);
    } else if (cave_distance_to_finish < 6) {
        LoadIT(7, &cave_carving_base_sprite);
        cave_carving_base_sprite.x = 104;
        cave_carving_base_sprite.y = 65;
        draw_masked_sprite(&cave_carving_base_sprite);
        FREE_SPRITE(cave_carving_base_sprite);
    }

    if (((*((unsigned short *)(cell - 2)) & SLIME_PIT) == SLIME_PIT && ((cave_party_cell & 7) != 0) &&
         ((cell[1] & WAY_LEFT) != 0)) ||
        ((*((unsigned short *)(cell + 2)) & SLIME_PIT) == SLIME_PIT && ((cave_party_cell & 7) != 7) &&
         (cell[1] & WAY_RIGHT)) ||
        ((*((unsigned short *)(cell - 16)) & SLIME_PIT) == SLIME_PIT && (cave_party_cell > 7) &&
         (cell[1] & WAY_BACK)) ||
        ((*((unsigned short *)(cell + 16)) & SLIME_PIT) == SLIME_PIT && (cave_party_cell < 56) &&
         (cell[1] & WAY_FRONT))) {
        LoadIT(1, &cave_slime_sprite);
        cave_slime_sprite.x = 87;
        cave_slime_sprite.y = 14;
        draw_masked_sprite(&cave_slime_sprite);
        if (has_sound != 0)
            play_sound(77);
        FREE_SPRITE(cave_slime_sprite);
    } else if (has_sound != 0) {
        play_cave_echo(cave_distance_to_finish);
    }
    KEEP_SCREEN_AS_BACKGROUND();
}

draw_cave_closed_walls(cell)
union CellWord *cell;
{
    if ((cell->word & (WAY_LEFT | WAY_RIGHT | WAY_FRONT | WAY_BACK)) == 15)
        return;
    request_disk(2);
    if (!(cell->bytes.ways & WAY_BACK))
        draw_masked_sprite(&cave_back_wall_sprite);
    if (!(cell->bytes.ways & WAY_FRONT))
        draw_masked_sprite(&cave_front_wall_sprite);
    if (!(cell->bytes.ways & WAY_RIGHT))
        draw_masked_sprite(&cave_right_wall_sprite);
    if (!(cell->bytes.ways & WAY_LEFT))
        draw_masked_sprite(&cave_left_wall_sprite);
}

/* The torch goes out; only the eyes of the party are left. */
void show_cave_darkness()
{
    int i;

    for (i = 0; i < 4; i++) {
        DRAW_BACKGROUND();
        draw_cave_party(&cave_party_sprite, 17, 0);
        switch_display_buffer();
    }
    for (i = 0; i < 6; i++) {
        DRAW_BACKGROUND();
        draw_masked_sprite(&cave_party_sprite);
        if ((i & 1) && i < 4)
            cave_short_torch_sprite.frame = 3;
        else if (i < 4)
            cave_short_torch_sprite.frame = 4;
        else
            cave_short_torch_sprite.frame = 4;
        draw_masked_sprite(&cave_short_torch_sprite);
        draw_masked_sprite(&cave_front_crack_sprite);
        draw_masked_sprite(&cave_small_stalagmite_sprite);
        draw_masked_sprite(&cave_large_stalagmite_sprite);
        switch_display_buffer();
    }
    request_disk(2);
    free_scene_sample_set();
    load_scene_sample_set(7);
    LoadIT(27, &cave_eyes_in_the_dark_sprite);
    cave_eyes_in_the_dark_sprite.x = 98;
    cave_eyes_in_the_dark_sprite.y = 55;
    cave_eyes_in_the_dark_sprite.frame = 4;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(50L);
    cave_eyes_in_the_dark_sprite.frame = 1;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(5L);
    for (i = 0; i < 6; i++) {
        if (i == 4) {
            play_sound(75);
        } else {
            SetRast(screen_rast_port, 0L);
            cave_eyes_in_the_dark_sprite.frame = i;
            draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
            switch_display_buffer();
            if (i == 1) {
                Delay(5L);
            } else {
                if (i & 1)
                    Delay(50L);
                else
                    Delay(25L);
                if (i > 1 && i < 6) {
                    cave_eyes_in_the_dark_sprite.frame = 1;
                    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
                    switch_display_buffer();
                    Delay(3L);
                }
            }
        }
    }
    cave_eyes_in_the_dark_sprite.frame = 0;
    draw_masked_sprite(&cave_eyes_in_the_dark_sprite);
    switch_display_buffer();
    Delay(150L);
    fade_palette_to_black();
    free_scene_sample_set();
    FREE_SPRITE(cave_eyes_in_the_dark_sprite);
}
