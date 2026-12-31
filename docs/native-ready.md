# What a native game has to carry over

This page sorts the recovered program for a later native version: what is a rule, what is
Amiga hardware, where the program waits, which globals belong together and where text is a
string. It states what the code does, with file and function. It proposes no design.

The native game is not built in this repository. It gets its own, `tales_definitive`, when the work on
it begins (owner's decision, 2026-12-31). This page is what that work starts from.

## What there is to start from

| Here | What a native game can do with it |
|---|---|
| `src/` | The rules, matched against the executable. Read them from here. The copies in `build/port-gen/` are generated from it for the port and are for no one to edit |
| `evidence/trace/*.poll` | 21 routes: inputs, seeds and sound commands of the original, by the steps of the game's own input reading. A native game that reads its input at the same steps can replay them |
| `build/trace/` (not in Git) | The original's state and pictures on those routes. They were recorded from the original and are the reference. Results of the port are not |
| `tools/route_check.py`, `tools/game_compare.py` | The comparison: every typed value of `recovery/data_model.json`, every picture, every sound command |
| `tools/paula_check.py`, `evidence/trace/*.hardware` | The sound hardware's writes frame by frame, and the chance events of the original's machine. A native game does not need those events: they are the machine's, not the game's |
| `port/` | The game on an emulated Amiga. It runs and proves the source. Its bitplanes, copper lists and 68000 driver are the machine and end here |
| `recovery/unrecovered_data.json` | The initial data nobody can explain. No route reads it, so a native game has no use for it either |

The original's data, pictures and font are not in Git and may not be: the player brings the disks.

Paths without a folder are below `src/recovered/`, so `ov10/ov10_F_0000` is
`src/recovered/ov10/ov10_F_0000.c`. Readable names are in
[names.json](../recovery/names.json), types in [data_model.json](../recovery/data_model.json).
What was compared with the original, and how, is in
[sdl3-port.md](sdl3-port.md#replay-checkpoint-2026-12-31).

## Arithmetic the rules depend on

The rules only come out the same with Aztec's arithmetic. Three routes went another way on the
host before this was reproduced.

| Fact | Where it decides something |
|---|---|
| `int` is 16 bits and wraps; `unsigned char` and `unsigned short` become `unsigned`; unsigned wins, also for `>>` | `plane_populate_course_objects` (ov05/ov05_F_467E): `f23 > r - 10` with an unsigned `r` below 10 is false. The host's 32-bit int makes it true and builds another course |
| `float` is Motorola FFP with the rounding of `mathffp.library` | The plane: ov05_F_0000, 131C, 1860, 1EFC, 2CD4, 318E, 3836, and `jg_follow_moving_platform` (ov11/ov11_F_5FB2). Nothing else uses `float` |
| A function without a declaration returns the low word of D0 | `jg_advance_event_track` (ov11/ov11_F_415A) asks `jg_find_event_at_world_x(...) < 0`: the player falls off the log |
| The random state is one 16-bit word, advanced by one routine for the whole game | `next_random_number` (resident_F_463E): `t = x + 0x9248; x = (t >> 3) ^ (t << 13)`. Idle scenes draw numbers too, so every pass counts |

`tools/aztec_int.py` lists the conversion rules with the measured compiler output in
`tests/test_aztec_int.py`. `port/ffp.c` holds the float operations.

## Modules

"Rules" are functions without a drawing, sound, disk or wait call of their own, or the part of
a function that decides. "Mixed" functions hold both and have to be cut.

| Module | Rules | Mixed: rule and presentation in one body | Presentation only |
|---|---|---|---|
| Contest, ov03 | `calculate_travel_days` | `game_run_adventure` (day loop, destinations 0x00-0x28, crash loss, rewards; 63 strings), `bank_cash_and_settle_rival` | |
| Start and end, ov04 | `initialize_location_treasure_tables`, `location_index_is_available`, `wrap_location_index`, `next_non_office_location_index` | `arc_load_locations`, `arc_load_treasures`, `invest_load_market_data` (read records and draw random numbers), `ui_choose_difficulty` (reseeds) | the opening (`run_opening_animation_sequence`, `show_opening_speech_left`, `_right`), `show_contest_magazine_cover`, `show_contest_ending_scene`, `show_credit_lines`, `show_closing_credits` |
| Flight, ov05 | `plane_generate_course_segment_types`, `plane_populate_course_objects`, `plane_append_object_record`, `plane_set_object_spawn_chances`, `plane_heading_nose_down` | `plane_update_flight_state`, `plane_check_segment_interactions`, `plane_update_segment_actors` and `plane_draw_and_check_segment_objects` (move the objects while drawing them), `plane_draw_scrolling_frame` (writes object x, current segment and the rival's position), `plane_scene` | `plane_draw_flight_progress` (but it counts the day up), `plane_shake_scene_object`, `plane_load_course_scene_assets` |
| Wealth comparison, ov06 | | `endgame_present_wealth_result` (draws random numbers for the scene) | the rest |
| Investments, ov07 | `invest_calculate_share_price`, `invest_update_daily_market` | `invest_trade_company_shares`, `invest_show_stock_change` (moves the event states on), `invest_run_office_menu` | header, rows, panel, bulletin |
| Mountains, ov08 | `reset_grid_entity_activity_for_life`, `_for_game` | `run_grid_movement_minigame` (whole player), `advance_grid_player_and_entities` (entities and their sprites) | `draw_grid_*`, `refresh_grid_view` |
| Photographs, ov09 | `get_timed_event_frame_limit`, `configure_timed_item_animation`, `load_timed_scene_route_indices` | `run_timed_event_minigame`, `update_timed_scene_event_slots`, `spawn_timed_scene_event` | `draw_timed_scene_*`, `place_timed_scene_event_sprite` |
| Caves, ov10 | `cave_column_delta`, `cave_row_delta`, `cave_cell_manhattan_distance` | `run_cave_maze_minigame` (party, wandering actor, time) | cell, wall, map and actor drawing, the timeout and traversal scenes |
| Jungle, ov11 | about 70 of 99 functions: input, player, platforms, events, actors, hazards, vines, camera and the level parser | `jg_run`, `jg_update_visible_events`, `jg_update_player_world_position` | background restore queue, scroll copy, status bar, `jg_draw_*` |
| Money Bin, ov12 | the wink test in `money_bin_scene`: fire in the pass with `j == 3` gives the coin once a stay | | the rest |
| Office, ov13 | | `office_select_destination`, `security_decode_challenge` (always returns 1 in the locked executable) | `initialize_office_menu_scene`, `animate_office_to_money_bin` |
| Rival, ov14 | the four choice functions, `set_rival_journey` | `advance_rival_turn` | |
| Map, `src/map/map.c` | nearest location and cursor bounds inside `map_select_destination` and `map_move_cursor_from_input` | all three `map_*` functions | `draw_map_cursor_marker`, `draw_map_option_outline` |

The cuts that matter most: the plane and the mountains move their objects in the function that
draws them, and the order of the drawing calls is the order of the random numbers.

## Hardware and system, and who touches it

| Subject | Functions | What it means without the machine |
|---|---|---|
| View and Copper | `InitAV` (ov04/ov04_F_1E36) builds two views; `switch_display_buffer` (resident_F_307C) swaps the back bitmap and loads the other list; `copy_palette_to_copper_lists` (resident_F_30F0) writes 32 colours into both lists | two 320 by 200 pictures of 5 planes, 32 colours, one swap |
| Palette | `fade_palette_to_target` and `fade_palette_to_black` (resident_F_31AA, 330E): 16 steps of one level per channel with `Delay(2)`; `advance_palette_cycle` (asm-reconstructed/resident_callback_61A0) rotates colours in the VBlank | a fade lasts 32 waited frames. The cycle runs on frames, not on passes |
| Blitter | `draw_masked_sprite` (resident_F_34E0) with `build_sprite_mask` (33E6) and the glue 4692; `BltBitMap` in 43 functions | colour 0 is transparent. `BltBitMap` does not clip: `jg_queue_background_restore_rectangle` (ov11/ov11_F_4696) asks for 8 pixels past the right edge and the start of the next row changes |
| Paula | the driver in asm-reconstructed; the game calls `play_sound(n)` and reads `audio_channel_0_stream` | sound numbers, and "channel 0 has ended" as a rule input |
| input.device, CIA, JOY1DAT | `poll_controller_and_keyboard_input` (resident_F_4376), `drain_input_key_queue` (4F62), `input_device_event_handler` (5064) | one poll gives a direction 1 to 8, bit 7 fire, or a key. Only the last key of the ring counts |
| VPOSR | `seed_random` (resident_F_4676) | the seed is the frame count until the difficulty choice, plus the beam's top bits |
| Disk | `request_disk` (resident_F_0FDE) waits for a volume; `LoadIT` (291E), `arc_read_index` (2816) and the decoders | records of twelve `.arc` files and two `.as` files. Loading has no rule effect |
| Memory | `allocate_memory_or_report` (3870), the free functions, `LoadSeg` and `FreeSeg` | nothing. No rule reads an address or the free size |

Only four C functions name a chip register: resident_F_33E6, 4376, 4676 and 4F62.

## Where the program waits

The game has no central clock. Time passes only in these places.

| Kind | Where |
|---|---|
| `Delay(n)`, n frames | menus and messages; the full list is `rg "Delay\(" src`. The longest are 300 in `endgame_present_wealth_result` and 150 in `play_cave_timeout_sequence` |
| The end of a pass | `switch_display_buffer` waits for the beam. The plane, jungle, mountains, photographs and caves have no other clock: a pass is as long as the A500 needs to draw it ([measured passes](sdl3-port.md#work-time-loops-paced-by-the-a500s-speed)) |
| Channel 0 | `while (audio_channel_0_stream != 0)`: game_run_adventure, advance_rival_turn, show_clue_screen, office_select_destination, map_select_destination, plane_scene, endgame_show_wealth_comparison, run_cave_maze_minigame, play_game_startup_sequence |
| The player | `wait_for_fire_input(n)` (resident_F_134C): n polls with `Delay(5)`, so at most 5n frames; `wait_for_input_bit_6` and resident_F_139A have no caller |
| Input without a frame | confirm_quit_game, pause_game, invest_trade_company_shares and invest_run_office_menu while idle: they poll as fast as the machine runs |
| A disk | `request_disk`: `Delay(20)` until the volume is there |

Rules that count passes, not frames: the cave's clock (15 idle passes are one unit,
`run_cave_maze_minigame`), the rounds of the photographs (30, 40 or 50 passes), the idle count
that calls the approaching object (`jg_initialize_approaching_object`), the entity timers of the
mountains, and the flight time that wins or costs a day (`plane_scene`: below 5 or above 11
passes a segment). Changing the length of a pass changes the difficulty, not the outcome of the
same inputs.

## State by subject

Offsets are DATA offsets of `G_h01_XXXX`.

| Subject | Globals |
|---|---|
| Contest | 46DF-46E6 difficulty, day, rival day, place, transmitter; 46E6-46F5 the four money values; 46FE coin latch; 4705 bombastium place; 4706 photograph winnings; 1424, 3AB2, 46C8 rival |
| Places and treasures | 4524 links, 470A 35 location records, 4C82 35 treasure slots, 0666 nearest place |
| Market | 4D60 day, 4D62 15 companies of 46 bytes, 5014 price charts, 33E2 traded flag |
| Map | 43D6-4523 sprites and cursor, A768 cursor sprite |
| Flight | 0A7A-0A90, 2F10-2F1C contacts, 5448-5E62 sprites and position, 5E64 segments, 606C object records of 14 bytes |
| Mountains | 0AC4, 0CD2, 0EE0 maps of 25 rows by 21 characters, 10F2, 1188, 121E entities, 33EE-34E1, 6EB0-7190 |
| Photographs | 3ACA-4355, 0468 place bits |
| Caves | 4356 the 64 cell words, 7194-7A8F |
| Jungle | 12C0-131F constants, 34E4-37F0, 7A90-A6C4 level, player and object records |
| Opening and office | 0320 and 0398 story tables, 50B0-536F, A6C6-A767 |
| Display | 1426-1925 palettes, 2EB4-2F0F view and bitmaps, 46CA-46D6, 5370-5426 |
| Input | 1EA4, 1F14 tables, 1F34-1F37, 536E, 4704, B1EA, B1EB, B28C-B311 ring |
| Audio | 1F9E-2A09 tables, 2A0A-2B8D channels, B1F0-B27D sample sets, B39A scores |
| Clock and chance | B1EC frames, B396, 3AB8 random state |
| Files and memory | 46DA, 4700, 6EAC, 9FA6, A7CE-A9CE, ADCA-B1E9, 542A-544D |

Not state of the game: 0000-0321 (overlay jump table), 3ABA-3AC7 (scanf scratch), B3A6-B3D5
(runtime). A saved game does not exist; nothing writes to a disk.

## Text

Strings, drawn by `draw_text` in Topaz 8 at a pixel position with two pens:

- all messages of `game_run_adventure`, `advance_rival_turn`, `request_disk`, quit and pause;
- difficulty, office labels, security system, map heading and details, play again, credits;
- the opening's story lines (tables 0320 and 0398: x, y, text), the guide's chapter lines (0668-06F2);
- every line of the investment office, "$50" in flight, cave and jungle, all numbers
  (`draw_decimal_value`, resident_F_09C0).

Strings from the disk: place names and descriptions (`loc.arc`), treasures (`loot.arc`),
companies and news (`invest.arc`), hints (`clues.arc`). They come as lines with a carriage
return (`copy_text_line`, resident_F_0976).

Pixels only: the title, the magazine cover with its headlines, the developer and producer
screens around the credit lines, the signs in the wealth scene, the map's buttons, the trade
buttons (EXIT picture, "Buy", "Sell") and the photograph album's captions. No string stands
behind them.

## Original faults a player can meet

They are rules of the original, so a native version has to decide about each.

- `show_contest_ending_scene`: `random % 3` selects from cases 0, 2 and 3. For 1 no voice is loaded.
- `show_random_clue` (resident_F_04FE) clears one byte behind its line buffer, without effect there.
- `run_timed_event_minigame` tests `flags[32]` after the first photograph: a byte of the saved
  frame pointer. The "taken" sound plays for the first picture and then only once picture five exists.
- `jg_run` reads up to three rows behind the level's thirteen when the camera stands at the right end.
- `jg_start_animation_sequence` reads the word at address 6 for mode 2 and kind 14.
- `invest_trade_company_shares` tests its key-repeat latch before setting it.
- `play_game_startup_sequence` and the other changes of scene free a sound's samples while it still
  plays when the disk is faster than the original's. The original never is.
- The sound driver can lose the start of a note: it switches a channel off for one frame, and Paula
  sometimes has not come to rest by then. The old sample goes on and the new one does not begin
  ([Paula](sdl3-port.md#paula-every-write-in-every-frame)). It happened twice in the four hours
  of the routes, by chance.
