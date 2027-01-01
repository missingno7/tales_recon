/* Photograph overlay (ov09), in original address order: Webby takes twelve pictures of animals that come
 * out from behind the plants. Readability grouping only; no claim of historical source filenames or
 * original object/TU boundaries.
 */

#include "game.h"

/* An animal is the number of its picture in the archive; two numbers look to the two sides. A rare one
 * is worth 500 dollars and the treasure of the place, the others 50.
 */
#define GORILLA 14
#define BEAR 15
#define MONKEY 16
#define ELEPHANT_1 17
#define ELEPHANT_2 18
#define LLAMA 19
#define LYNX_1 20
#define LYNX_2 21
#define RHINOCEROS_1 22
#define RHINOCEROS_2 23
#define TIGER_1 24
#define TIGER_2 25
#define ZEBRA_1 26
#define ZEBRA_2 27
#define MOOSE_1 28
#define MOOSE_2 29
#define RARE(animal) (animal + 16)
#define ANIMALS 32

#define FILM 12
#define PICTURE_HEIGHT 176L

/* Where Webby aims. */
#define AIM_LEFT 0
#define AIM_AHEAD 1
#define AIM_RIGHT 2

/* An animal in the picture. Its place is behind one of the plants, from 1; 0 is none. The frames from 3
 * on are those of an animal startled by the flash.
 */
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};

/* The places an animal fits behind, and what is subtracted from the place's corner. */
struct AnimalFacts {
    char places;
    char unused;
    int anchor_x, anchor_y;
};

struct Point {
    int x, y;
};

struct Row {
    int animals[5];
};

extern unsigned int photo_rare_animal;
extern unsigned int photo_animals[6];
extern struct Row photo_animals_of_place[6];
extern struct AnimalFacts photo_animal_facts[ANIMALS];
extern struct ShownAnimal photo_shown_animals[3];
extern char photo_place_bits[14];
extern char photo_film;
extern char photo_rare_chance;
extern unsigned char photo_aim, photo_rounds;
unsigned char photo_startled_frame();
extern char photography_scene_palette[1], photography_flash_palette[1];

extern struct Sprite photo_foreground_1_sprite, photo_foreground_2_sprite, photo_foreground_3_sprite, photo_foreground_4_sprite;
extern struct Sprite photo_foreground_5_sprite, photo_foreground_6_sprite, photo_foreground_7_sprite, photo_foreground_8_sprite;
extern struct Sprite photo_foreground_9_sprite, photo_foreground_10_sprite, photo_foreground_11_sprite, photo_foreground_12_sprite;
extern struct Sprite photo_foreground_13_sprite;
extern struct Sprite photo_gorilla_sprite, photo_bear_sprite, photo_monkey_sprite, photo_elephant_1_sprite, photo_elephant_2_sprite;
extern struct Sprite photo_llama_sprite, photo_lynx_1_sprite, photo_lynx_2_sprite, photo_rhinoceros_1_sprite, photo_rhinoceros_2_sprite;
extern struct Sprite photo_tiger_1_sprite, photo_tiger_2_sprite, photo_zebra_1_sprite, photo_zebra_2_sprite, photo_moose_1_sprite, photo_moose_2_sprite;
extern struct Sprite photo_bonus_animal_sprite, photo_webby_sprite, photo_album_page_sprite;
extern struct Sprite photo_alarm_clock_sprite, photo_clock_hand_sprite, photo_shutter_hand_sprite, photo_film_roll_sprite;
extern int shutdown_av();

#define DRAW_PICTURE_BACKGROUND() \
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, PICTURE_HEIGHT, 192L, 255L, 0L)
#define PLACE_SPRITE(sprite, left, top) \
    sprite.x = left; \
    sprite.y = top
#define PLACES_OF(animal) *((unsigned char *)photo_animal_facts + (long)(animal - 14) * 6)

/* One roll of film. Returns 1 when a rare animal is on it. */
photo_run(place)
int place;
{
    int key;
    unsigned int i;
    char passes_a_round;
    int hand_places[6];
    char taken[FILM];
    struct Point album_places[FILM];
    char animal;
    long main_archive;
    int passes;
    char clock_runs;
    int unused;
    char unused_too;
    int taken_count;
    struct AnimalFacts *facts;
    int has_rare_animal;
    int is_over;
    char has_startled;

    has_rare_animal = 0;
    is_over = 0;
    has_startled = 0;
    clock_runs = 0;
    unused_too = 0;
    taken_count = 0;
    animal = 0;

    minigame_cash_winnings = 0;
    free_scene_sample_set();
    SetRast(screen_rast_port, 0L);
    request_disk(2);
    load_scene_sample_set(10);
    main_archive = arc_file;
    request_disk(2);
    arc_file = Open("DT2:ps.arc", 1005L);
    arc_read_index(arc_file);
    i = next_random_number() & 15;

    switch (place) {
    case 1:
        if (i < 5)
            photo_rare_animal = RARE(BEAR);
        else if (i < 10)
            photo_rare_animal = RARE(MOOSE_1);
        else
            photo_rare_animal = RARE(LYNX_2);
        break;
    case 2:
        if (i < 2)
            photo_rare_animal = RARE(GORILLA);
        else if (i < 4)
            photo_rare_animal = RARE(BEAR);
        else if (i < 6)
            photo_rare_animal = RARE(LYNX_2);
        else if (i < 8)
            photo_rare_animal = RARE(LLAMA);
        else if (i < 10)
            photo_rare_animal = RARE(TIGER_1);
        else if (i < FILM)
            photo_rare_animal = RARE(ZEBRA_2);
        else
            photo_rare_animal = RARE(ELEPHANT_2);
        break;
    case 3:
        if (i & 1)
            photo_rare_animal = RARE(LLAMA);
        else
            photo_rare_animal = RARE(MONKEY);
        break;
    case 4:
        if (i < 3)
            photo_rare_animal = RARE(RHINOCEROS_1);
        else if (i < 6)
            photo_rare_animal = RARE(RHINOCEROS_2);
        else if (i < 9)
            photo_rare_animal = RARE(ELEPHANT_1);
        else if (i < FILM)
            photo_rare_animal = RARE(ELEPHANT_2);
        else if (i < 15)
            photo_rare_animal = RARE(ZEBRA_1);
        else
            photo_rare_animal = RARE(ZEBRA_2);
        break;
    case 5:
        if (i < 3)
            photo_rare_animal = RARE(RHINOCEROS_1);
        else if (i < 6)
            photo_rare_animal = RARE(RHINOCEROS_2);
        else if (i < 9)
            photo_rare_animal = RARE(ELEPHANT_1);
        else if (i < FILM)
            photo_rare_animal = RARE(ELEPHANT_2);
        else if (i < 15)
            photo_rare_animal = RARE(TIGER_1);
        else
            photo_rare_animal = RARE(TIGER_2);
        break;
    case 0:
    case 6:
    default:
        if (i < 5)
            photo_rare_animal = RARE(GORILLA);
        else if (i < 10)
            photo_rare_animal = RARE(MONKEY);
        else if (i < 13)
            photo_rare_animal = RARE(TIGER_1);
        else
            photo_rare_animal = RARE(TIGER_2);
        break;
    }

    unread_scene_flag = 1;
    passes = 0;
    hand_places[0] = 118;
    hand_places[1] = 126;
    hand_places[2] = 120;
    hand_places[3] = 125;
    hand_places[4] = 178;
    hand_places[5] = 112;
    album_places[0].x = 70;
    album_places[0].y = 50;
    album_places[1].x = 142;
    album_places[1].y = 49;
    album_places[2].x = 218;
    album_places[2].y = 51;
    album_places[3].x = 284;
    album_places[3].y = 51;
    album_places[4].x = 72;
    album_places[4].y = 109;
    album_places[5].x = 142;
    album_places[5].y = 108;
    album_places[6].x = 217;
    album_places[6].y = 108;
    album_places[7].x = 286;
    album_places[7].y = 108;
    album_places[8].x = 69;
    album_places[8].y = 166;
    album_places[9].x = 144;
    album_places[9].y = 166;
    album_places[10].x = 219;
    album_places[10].y = 164;
    album_places[11].x = 290;
    album_places[11].y = 164;

    for (i = 0; i < FILM; i++)
        taken[i] = 0;
    for (i = 0; i < 6; i++)
        photo_animals[i] = 0;

    request_disk(2);
    LoadIT(0, archive_image_bitmap);
    LoadIT(1, &photo_foreground_1_sprite);
    photo_foreground_1_sprite.x = 3;
    photo_foreground_1_sprite.y = 63;
    LoadIT(2, &photo_foreground_2_sprite);
    photo_foreground_2_sprite.x = 1;
    photo_foreground_2_sprite.y = 90;
    LoadIT(3, &photo_foreground_3_sprite);
    photo_foreground_3_sprite.x = 41;
    photo_foreground_3_sprite.y = 120;
    LoadIT(4, &photo_foreground_4_sprite);
    photo_foreground_4_sprite.x = 70;
    photo_foreground_4_sprite.y = 47;
    LoadIT(5, &photo_foreground_5_sprite);
    photo_foreground_5_sprite.x = 140;
    photo_foreground_5_sprite.y = 47;
    LoadIT(6, &photo_foreground_6_sprite);
    photo_foreground_6_sprite.x = 141;
    photo_foreground_6_sprite.y = 53;
    LoadIT(7, &photo_foreground_7_sprite);
    photo_foreground_7_sprite.x = 141;
    photo_foreground_7_sprite.y = 99;
    LoadIT(8, &photo_foreground_8_sprite);
    photo_foreground_8_sprite.x = 182;
    photo_foreground_8_sprite.y = 62;
    LoadIT(9, &photo_foreground_9_sprite);
    photo_foreground_9_sprite.x = 249;
    photo_foreground_9_sprite.y = 71;
    LoadIT(10, &photo_foreground_10_sprite);
    photo_foreground_10_sprite.x = 274;
    photo_foreground_10_sprite.y = 67;
    LoadIT(11, &photo_foreground_11_sprite);
    photo_foreground_11_sprite.x = 232;
    photo_foreground_11_sprite.y = 113;
    LoadIT(12, &photo_foreground_12_sprite);
    photo_foreground_12_sprite.x = 217;
    photo_foreground_12_sprite.y = 138;
    LoadIT(13, &photo_foreground_13_sprite);
    photo_foreground_13_sprite.x = 238;
    photo_foreground_13_sprite.y = 28;

    photo_choose_animals(place);
    request_disk(2);

    for (i = 0; i < 6; i++) {
        if (i > 0 && photo_animals[i] == photo_animals[0])
            continue;
        switch (photo_animals[i]) {
        case GORILLA:
            LoadIT(14, &photo_gorilla_sprite);
            break;
        case BEAR:
            LoadIT(15, &photo_bear_sprite);
            break;
        case MONKEY:
            LoadIT(16, &photo_monkey_sprite);
            break;
        case ELEPHANT_1:
            LoadIT(17, &photo_elephant_1_sprite);
            break;
        case ELEPHANT_2:
            LoadIT(18, &photo_elephant_2_sprite);
            break;
        case LLAMA:
            LoadIT(19, &photo_llama_sprite);
            break;
        case LYNX_1:
            LoadIT(20, &photo_lynx_1_sprite);
            break;
        case LYNX_2:
            LoadIT(21, &photo_lynx_2_sprite);
            break;
        case RHINOCEROS_1:
            LoadIT(22, &photo_rhinoceros_1_sprite);
            break;
        case RHINOCEROS_2:
            LoadIT(23, &photo_rhinoceros_2_sprite);
            break;
        case TIGER_1:
            LoadIT(24, &photo_tiger_1_sprite);
            break;
        case TIGER_2:
            LoadIT(25, &photo_tiger_2_sprite);
            break;
        case ZEBRA_1:
            LoadIT(26, &photo_zebra_1_sprite);
            break;
        case ZEBRA_2:
            LoadIT(27, &photo_zebra_2_sprite);
            break;
        case MOOSE_1:
            LoadIT(28, &photo_moose_1_sprite);
            break;
        case MOOSE_2:
            LoadIT(29, &photo_moose_2_sprite);
            break;
        }
    }

    LoadIT(photo_rare_animal, &photo_bonus_animal_sprite);
    LoadIT(46, &photo_webby_sprite);
    photo_webby_sprite.x = 117;
    photo_webby_sprite.y = 112;
    photo_aim = AIM_AHEAD;
    LoadIT(47, &photo_alarm_clock_sprite);
    photo_alarm_clock_sprite.x = 8;
    photo_alarm_clock_sprite.y = 176;
    LoadIT(48, &photo_clock_hand_sprite);
    photo_clock_hand_sprite.x = 8;
    photo_clock_hand_sprite.y = 176;
    photo_rounds = 0;
    LoadIT(49, &photo_shutter_hand_sprite);
    photo_shutter_hand_sprite.frame = 1;
    photo_shutter_hand_sprite.x = hand_places[photo_aim * 2];
    photo_shutter_hand_sprite.y = hand_places[photo_aim * 2 + 1];
    LoadIT(50, &photo_film_roll_sprite);
    photo_film_roll_sprite.x = 272;
    photo_film_roll_sprite.y = 178;
    play_sound(NO_SOUND);
    photo_film = FILM;

    for (i = 0; i < 3; i++) {
        photo_shown_animals[i].place = 0;
        photo_shown_animals[i].animal = 0;
    }

    facts = photo_animal_facts;
    for (i = 0; i <= ANIMALS - 1; i++, facts++) {
        switch (i + 14) {
        case GORILLA:
        case RARE(GORILLA):
            facts->places = 12;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case BEAR:
        case RARE(BEAR):
            facts->places = 12;
            facts->anchor_x = 48;
            facts->anchor_y = 46;
            break;
        case MONKEY:
        case RARE(MONKEY):
            facts->places = 12;
            facts->anchor_x = 32;
            facts->anchor_y = 32;
            break;
        case ELEPHANT_1:
        case RARE(ELEPHANT_1):
            facts->places = 2;
            facts->anchor_x = 64;
            facts->anchor_y = 62;
            break;
        case ELEPHANT_2:
        case RARE(ELEPHANT_2):
            facts->places = 1;
            facts->anchor_x = 64;
            facts->anchor_y = 62;
            break;
        case LLAMA:
        case RARE(LLAMA):
            facts->places = 4;
            facts->anchor_x = 32;
            facts->anchor_y = 32;
            break;
        case LYNX_2:
        case RARE(LYNX_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case RHINOCEROS_1:
        case RARE(RHINOCEROS_1):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 45;
            break;
        case RHINOCEROS_2:
        case RARE(RHINOCEROS_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 45;
            break;
        case TIGER_1:
        case ZEBRA_1:
        case RARE(TIGER_1):
        case RARE(ZEBRA_1):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case LYNX_1:
        case TIGER_2:
        case ZEBRA_2:
        case RARE(LYNX_1):
        case RARE(TIGER_2):
        case RARE(ZEBRA_2):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case MOOSE_1:
        case RARE(MOOSE_1):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 44;
            break;
        case MOOSE_2:
        case RARE(MOOSE_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 44;
            break;
        default:
            break;
        }
    }

    if (difficulty_level == 0)
        passes_a_round = 50;
    else if (difficulty_level == 1)
        passes_a_round = 40;
    else
        passes_a_round = 30;

    palette_cycle_callback_index = 0;
    palette_cycle_countdown_step = 0;
    fade_palette_to_black();
    SetRast(screen_rast_port, 0L);
    DRAW_PICTURE_BACKGROUND();
    photo_draw_status((int)clock_runs);
    photo_update_animals();
    draw_masked_sprite(&photo_webby_sprite);
    photo_shutter_hand_sprite.frame = photo_aim;
    photo_shutter_hand_sprite.x = hand_places[photo_aim * 2];
    photo_shutter_hand_sprite.y = hand_places[photo_aim * 2 + 1];
    draw_masked_sprite(&photo_shutter_hand_sprite);
    switch_display_buffer();
    palette_fade_target = photography_scene_palette;
    fade_palette_to_target(photography_scene_palette);
    SetRast(screen_rast_port, 0L);
    clear_input_direction_and_fire_state();

    while (!is_over) {
        key = 0;
        key = poll_controller_and_keyboard_input();
        clear_input_direction_and_fire_state();
        DRAW_PICTURE_BACKGROUND();
        photo_draw_status((int)clock_runs);
        if (photo_shown_animals[photo_aim].place == 0)
            has_startled = 0;
        if (!has_startled && (key & FIRE)) {
            key = 0;
            play_sound(106);
            photo_film--;
            if (photo_film < 0)
                break;
            if (!has_startled) {
                if (!(photo_shown_animals[(long)photo_aim].frame >=
                      photo_startled_frame(&photo_shown_animals[photo_aim]))) {
                    photo_startle_animal(&photo_shown_animals[photo_aim]);
                    taken[taken_count] = (char)photo_shown_animals[photo_aim].animal;
                    if (taken[taken_count] == photo_rare_animal)
                        play_sound(108);
                    else if (taken[i] != 0)
                        play_sound(107);
                    has_startled = 1;
                }
            }
            taken_count++;
            unused = photo_shown_animals[photo_aim].place;
            for (i = 0; i < 4; i++) {
                SetRast(screen_rast_port, 0L);
                DRAW_PICTURE_BACKGROUND();
                photo_draw_status((int)clock_runs);
                photo_update_animals();
                draw_masked_sprite(&photo_webby_sprite);
                if (unused)
                    ;
                if (i == 0) {
                    copy_palette_to_color_map(photography_flash_palette);
                    copy_palette_to_copper_lists();
                    switch_display_buffer();
                    palette_fade_target = photography_scene_palette;
                    fade_palette_to_target(photography_scene_palette);
                } else {
                    switch_display_buffer();
                }
            }
            continue;
        }

        {
            if ((key & DIRECTION) == UP_LEFT || (key & DIRECTION) == LEFT) {
                key = 0;
                if (photo_aim != AIM_LEFT)
                    play_sound(109);
                photo_aim = AIM_LEFT;
            } else if ((key & DIRECTION) == UP_RIGHT || (key & DIRECTION) == RIGHT) {
                key = 0;
                if (photo_aim != AIM_RIGHT)
                    play_sound(109);
                photo_aim = AIM_RIGHT;
            } else if ((key & DIRECTION) == UP) {
                key = 0;
                if (photo_aim != AIM_AHEAD)
                    play_sound(109);
                photo_aim = AIM_AHEAD;
            }
        }
        photo_update_animals();
        draw_masked_sprite(&photo_webby_sprite);
        photo_shutter_hand_sprite.frame = photo_aim;
        photo_shutter_hand_sprite.x = hand_places[photo_aim * 2];
        photo_shutter_hand_sprite.y = hand_places[photo_aim * 2 + 1];
        draw_masked_sprite(&photo_shutter_hand_sprite);
        switch_display_buffer();
        {
            if (passes++ > passes_a_round) {
                passes = 0;
                if (clock_runs)
                    photo_rounds++;
                else
                    clock_runs = 1;
            }
        }
        if (photo_film <= 0 || photo_rounds > 10)
            is_over = 1;
    }

    FREE_SPRITE(photo_foreground_1_sprite);
    FREE_SPRITE(photo_foreground_2_sprite);
    FREE_SPRITE(photo_foreground_3_sprite);
    FREE_SPRITE(photo_foreground_4_sprite);
    FREE_SPRITE(photo_foreground_5_sprite);
    FREE_SPRITE(photo_foreground_6_sprite);
    FREE_SPRITE(photo_foreground_7_sprite);
    FREE_SPRITE(photo_foreground_8_sprite);
    FREE_SPRITE(photo_foreground_9_sprite);
    FREE_SPRITE(photo_foreground_10_sprite);
    FREE_SPRITE(photo_foreground_11_sprite);
    FREE_SPRITE(photo_foreground_12_sprite);
    FREE_SPRITE(photo_foreground_13_sprite);
    free_scene_sample_set();
    SetRast(screen_rast_port, 0L);

    for (i = 0; i < ANIMALS; i++) {
        switch (i + 14) {
        case MONKEY:
        case ELEPHANT_1:
        case ELEPHANT_2:
        case LLAMA:
        case RARE(MONKEY):
        case RARE(ELEPHANT_1):
        case RARE(ELEPHANT_2):
        case RARE(LLAMA):
            break;
        default:
            photo_animal_facts[i].anchor_x = 44;
            photo_animal_facts[i].anchor_y = 44;
            break;
        }
    }

    for (i = 0; i < FILM; i++) {
        if (taken[i] == photo_rare_animal)
            animal = photo_rare_animal - 16;
        else
            animal = taken[i];
        switch ((int)animal) {
        case GORILLA:
            photo_gorilla_sprite.x = album_places[i].x - photo_animal_facts[0].anchor_x;
            photo_gorilla_sprite.y = album_places[i].y - photo_animal_facts[0].anchor_y;
            photo_gorilla_sprite.frame = 0;
            draw_masked_sprite(&photo_gorilla_sprite);
            break;
        case BEAR:
            photo_bear_sprite.x = album_places[i].x - photo_animal_facts[1].anchor_x;
            photo_bear_sprite.y = album_places[i].y - photo_animal_facts[1].anchor_y;
            photo_bear_sprite.frame = 0;
            draw_masked_sprite(&photo_bear_sprite);
            break;
        case MONKEY:
            photo_monkey_sprite.x = album_places[i].x - photo_animal_facts[2].anchor_x;
            photo_monkey_sprite.y = album_places[i].y - photo_animal_facts[2].anchor_y;
            photo_monkey_sprite.frame = 0;
            draw_masked_sprite(&photo_monkey_sprite);
            break;
        case ELEPHANT_1:
            photo_elephant_1_sprite.x = album_places[i].x - photo_animal_facts[3].anchor_x + 8;
            photo_elephant_1_sprite.y = album_places[i].y - photo_animal_facts[3].anchor_y + 8;
            photo_elephant_1_sprite.frame = 0;
            draw_masked_sprite(&photo_elephant_1_sprite);
            break;
        case ELEPHANT_2:
            photo_elephant_2_sprite.x = album_places[i].x - photo_animal_facts[4].anchor_x + 8;
            photo_elephant_2_sprite.y = album_places[i].y - photo_animal_facts[4].anchor_y + 8;
            photo_elephant_2_sprite.frame = 0;
            draw_masked_sprite(&photo_elephant_2_sprite);
            break;
        case LLAMA:
            photo_llama_sprite.x = album_places[i].x - photo_animal_facts[5].anchor_x;
            photo_llama_sprite.y = album_places[i].y - photo_animal_facts[5].anchor_y;
            photo_llama_sprite.frame = 0;
            draw_masked_sprite(&photo_llama_sprite);
            break;
        case LYNX_1:
            photo_lynx_1_sprite.x = album_places[i].x - photo_animal_facts[6].anchor_x;
            photo_lynx_1_sprite.y = album_places[i].y - photo_animal_facts[6].anchor_y;
            photo_lynx_1_sprite.frame = 0;
            draw_masked_sprite(&photo_lynx_1_sprite);
            break;
        case LYNX_2:
            photo_lynx_2_sprite.x = album_places[i].x - photo_animal_facts[7].anchor_x;
            photo_lynx_2_sprite.y = album_places[i].y - photo_animal_facts[7].anchor_y;
            photo_lynx_2_sprite.frame = 0;
            draw_masked_sprite(&photo_lynx_2_sprite);
            break;
        case RHINOCEROS_1:
            photo_rhinoceros_1_sprite.x = album_places[i].x - photo_animal_facts[8].anchor_x;
            photo_rhinoceros_1_sprite.y = album_places[i].y - photo_animal_facts[8].anchor_y;
            photo_rhinoceros_1_sprite.frame = 0;
            draw_masked_sprite(&photo_rhinoceros_1_sprite);
            break;
        case RHINOCEROS_2:
            photo_rhinoceros_2_sprite.x = album_places[i].x - photo_animal_facts[9].anchor_x;
            photo_rhinoceros_2_sprite.y = album_places[i].y - photo_animal_facts[9].anchor_y;
            photo_rhinoceros_2_sprite.frame = 0;
            draw_masked_sprite(&photo_rhinoceros_2_sprite);
            break;
        case TIGER_1:
            photo_tiger_1_sprite.x = album_places[i].x - photo_animal_facts[10].anchor_x;
            photo_tiger_1_sprite.y = album_places[i].y - photo_animal_facts[10].anchor_y;
            photo_tiger_1_sprite.frame = 0;
            draw_masked_sprite(&photo_tiger_1_sprite);
            break;
        case TIGER_2:
            photo_tiger_2_sprite.x = album_places[i].x - photo_animal_facts[11].anchor_x;
            photo_tiger_2_sprite.y = album_places[i].y - photo_animal_facts[11].anchor_y;
            photo_tiger_2_sprite.frame = 0;
            draw_masked_sprite(&photo_tiger_2_sprite);
            break;
        case ZEBRA_1:
            photo_zebra_1_sprite.x = album_places[i].x - photo_animal_facts[12].anchor_x;
            photo_zebra_1_sprite.y = album_places[i].y - photo_animal_facts[12].anchor_y;
            photo_zebra_1_sprite.frame = 0;
            draw_masked_sprite(&photo_zebra_1_sprite);
            break;
        case ZEBRA_2:
            photo_zebra_2_sprite.x = album_places[i].x - photo_animal_facts[13].anchor_x;
            photo_zebra_2_sprite.y = album_places[i].y - photo_animal_facts[13].anchor_y;
            photo_zebra_2_sprite.frame = 0;
            draw_masked_sprite(&photo_zebra_2_sprite);
            break;
        case MOOSE_1:
            photo_moose_1_sprite.x = album_places[i].x - photo_animal_facts[14].anchor_x;
            photo_moose_1_sprite.y = album_places[i].y - photo_animal_facts[14].anchor_y;
            photo_moose_1_sprite.frame = 0;
            draw_masked_sprite(&photo_moose_1_sprite);
            break;
        case MOOSE_2:
            photo_moose_2_sprite.x = album_places[i].x - photo_animal_facts[15].anchor_x;
            photo_moose_2_sprite.y = album_places[i].y - photo_animal_facts[15].anchor_y;
            photo_moose_2_sprite.frame = 0;
            draw_masked_sprite(&photo_moose_2_sprite);
            break;
        default:
            break;
        }

        if (taken[i] == photo_rare_animal) {
            photo_bonus_animal_sprite.x =
                album_places[i].x - photo_animal_facts[photo_rare_animal - 14].anchor_x;
            photo_bonus_animal_sprite.y =
                album_places[i].y - photo_animal_facts[photo_rare_animal - 14].anchor_y;
            if (photo_rare_animal == RARE(ELEPHANT_1) || photo_rare_animal == RARE(ELEPHANT_2)) {
                photo_bonus_animal_sprite.x += 8;
                photo_bonus_animal_sprite.y += 8;
            }
            photo_bonus_animal_sprite.frame = 0;
            if (photo_rare_animal == RARE(GORILLA))
                photo_bonus_animal_sprite.frame = 1;
            draw_masked_sprite(&photo_bonus_animal_sprite);
        }
    }

    for (i = 0; i < 6; i++) {
        if (i > 0 && photo_animals[i] == photo_animals[0])
            continue;
        switch (photo_animals[i]) {
        case GORILLA:
            FREE_SPRITE(photo_gorilla_sprite);
            break;
        case BEAR:
            FREE_SPRITE(photo_bear_sprite);
            break;
        case MONKEY:
            FREE_SPRITE(photo_monkey_sprite);
            break;
        case ELEPHANT_1:
            FREE_SPRITE(photo_elephant_1_sprite);
            break;
        case ELEPHANT_2:
            FREE_SPRITE(photo_elephant_2_sprite);
            break;
        case LLAMA:
            FREE_SPRITE(photo_llama_sprite);
            break;
        case LYNX_1:
            FREE_SPRITE(photo_lynx_1_sprite);
            break;
        case LYNX_2:
            FREE_SPRITE(photo_lynx_2_sprite);
            break;
        case RHINOCEROS_1:
            FREE_SPRITE(photo_rhinoceros_1_sprite);
            break;
        case RHINOCEROS_2:
            FREE_SPRITE(photo_rhinoceros_2_sprite);
            break;
        case TIGER_1:
            FREE_SPRITE(photo_tiger_1_sprite);
            break;
        case TIGER_2:
            FREE_SPRITE(photo_tiger_2_sprite);
            break;
        case ZEBRA_1:
            FREE_SPRITE(photo_zebra_1_sprite);
            break;
        case ZEBRA_2:
            FREE_SPRITE(photo_zebra_2_sprite);
            break;
        case MOOSE_1:
            FREE_SPRITE(photo_moose_1_sprite);
            break;
        case MOOSE_2:
            FREE_SPRITE(photo_moose_2_sprite);
            break;
        }
    }

    FREE_SPRITE(photo_bonus_animal_sprite);
    FREE_SPRITE(photo_webby_sprite);
    FREE_SPRITE(photo_alarm_clock_sprite);
    FREE_SPRITE(photo_clock_hand_sprite);
    FREE_SPRITE(photo_shutter_hand_sprite);
    FREE_SPRITE(photo_film_roll_sprite);
    fade_palette_to_black();
    request_disk(2);
    LoadIT(51, &photo_album_page_sprite);
    photo_album_page_sprite.x = 0;
    photo_album_page_sprite.y = 0;
    photo_album_page_sprite.frame = 0;
    draw_masked_sprite(&photo_album_page_sprite);
    FREE_SPRITE(photo_album_page_sprite);

    for (i = 0; i < FILM; i++) {
        if (taken[i] == photo_rare_animal) {
            draw_text(album_places[i].x - 38, album_places[i].y + 3, "$", 0, 0);
            draw_decimal_value(album_places[i].x - 30, album_places[i].y + 3, 500L, 0, 0, 0);
            minigame_cash_winnings += 500;
            has_rare_animal = 1;
        } else if (taken[i] != 0) {
            draw_text(album_places[i].x - 38, album_places[i].y + 3, "$", 0, 0);
            draw_decimal_value(album_places[i].x - 30, album_places[i].y + 3, 50L, 0, 0, 0);
            minigame_cash_winnings += 50;
        }
    }

    draw_text(144, 184, "$", 0, 0);
    draw_decimal_value(152, 184, minigame_cash_winnings, 0, 0, 0);
    total_money += minigame_cash_winnings;
    switch_display_buffer();
    palette_fade_target = photography_scene_palette;
    fade_palette_to_target(photography_scene_palette);
    clear_input_direction_and_fire_state();
    wait_for_fire_input(40);
    Close(arc_file);
    arc_file = main_archive;
    arc_read_index(arc_file);
    if (has_rare_animal)
        map_location_table[current_location].player_has_treasure = 1;
    game_day++;
    return has_rare_animal;
}

/* The rare animal of this place is among them in its common form, too. */
photo_choose_animals(place)
int place;
{
    unsigned int i;

    photo_animals[0] = photo_rare_animal - 16;
    i = 1;
    do {
        photo_animals[i] = photo_animals_of_place[place - 1].animals[i - 1];
        ++i;
    } while (i < 6);
}

/* An animal that already shows this frame cannot be startled again. */
unsigned char photo_startled_frame(shown)
struct ShownAnimal *shown;
{
    if (!shown->place)
        return 0;
    if (shown->animal == MONKEY || shown->animal == RARE(MONKEY))
        return 4;
    return 3;
}

photo_startle_animal(shown)
struct ShownAnimal *shown;
{
    if (shown->animal == MONKEY || shown->animal == RARE(MONKEY)) {
        shown->ticks = 1;
        shown->frame = 4;
    } else if (shown->animal == LLAMA || shown->animal == RARE(LLAMA)) {
        shown->ticks = 0;
        shown->step = 0;
        shown->frame = 3;
    } else {
        shown->ticks = 1;
        shown->frame = 3;
    }
}

photo_draw_status(clock_runs)
char clock_runs;
{
    *screen_foreground_pen = 4;
    DRAW_LINE(0, 176, 319, 176);
    DRAW_LINE(0, 199, 319, 199);
    DRAW_LINE(0, 176, 0, 199);
    DRAW_LINE(319, 176, 319, 199);
    draw_masked_sprite(&photo_alarm_clock_sprite);
    if (clock_runs)
        draw_masked_sprite(&photo_clock_hand_sprite);
    draw_masked_sprite(&photo_film_roll_sprite);
    draw_decimal_value(300, 183, (long)photo_film, 1, 0, 1);
}

/* A new animal comes to each empty side by chance, more often as the time runs out. Each kind has its own
 * way to come out, to look around and to leave; the later it is, the sooner it leaves. */
photo_update_animals()
{
    int i;
    int left_is_taken;
    int middle_is_taken;
    int right_is_taken;
    int chance;
    register struct ShownAnimal *shown;

    left_is_taken = 0;
    middle_is_taken = 0;
    right_is_taken = 0;
    for (i = 0; i < 3; i++) {
        if ((photo_shown_animals)[i].place) {
            if (i == 0)
                left_is_taken = 1;
            else if (i == 1)
                middle_is_taken = 1;
            else
                right_is_taken = 1;
        }
    }

    if (photo_rounds > 8) {
        if (difficulty_level < 2) {
            photo_rare_chance = 25;
            chance = 90;
        } else {
            photo_rare_chance = 15;
            chance = 80;
        }
    } else if (photo_rounds > 2) {
        if (difficulty_level < 2) {
            photo_rare_chance = 40;
            chance = 35;
        } else {
            photo_rare_chance = 20;
            chance = 20;
        }
    } else {
        if (difficulty_level < 2) {
            photo_rare_chance = 50;
            chance = 15;
        } else {
            photo_rare_chance = 25;
            chance = 8;
        }
    }

    if (!left_is_taken && (unsigned)next_random_number() % 100 < chance)
        photo_new_animal(0);
    if (!right_is_taken && (unsigned)next_random_number() % 100 < chance)
        photo_new_animal(2);
    if (!middle_is_taken && (unsigned)next_random_number() % 100 < chance)
        photo_new_animal(1);

    shown = photo_shown_animals;
    for (i = 0; i < 3; i++, shown++) {
        if (!shown->place)
            continue;
        switch (shown->animal) {
        case GORILLA:
        case RARE(GORILLA):
            if (shown->animal == GORILLA)
                photo_draw_animal(shown, &photo_gorilla_sprite);
            else
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 0)
                        shown->frame = 1;
                    else
                        shown->place = 0;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step == 2 && photo_rounds > 5)
                        shown->place = 0;
                    else if (shown->step == 2) {
                        shown->step = 0;
                        shown->frame = 0;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case BEAR:
        case RARE(BEAR):
            photo_draw_animal(shown, &photo_bear_sprite);
            if (shown->animal == RARE(BEAR))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->place = 0;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 0;
                    shown->step = 2;
                }
                break;
            case 2:
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 7;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case MONKEY:
        case RARE(MONKEY):
            photo_draw_animal(shown, &photo_monkey_sprite);
            if (shown->animal == RARE(MONKEY))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2 && photo_rounds > 5)
                        shown->place = 0;
                    else if (shown->step == 2)
                        shown->frame = 3;
                    else if (shown->step == 3) {
                        shown->frame = 2;
                        shown->step = 4;
                    } else if (shown->step == 5)
                        shown->place = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->step = 2;
                        shown->frame = 1;
                    } else if (shown->step == 4) {
                        shown->step = 5;
                        shown->frame = 1;
                    }
                }
                break;
            case 3:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 3;
                }
                break;
            case 4:
            case 5:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 5)
                        shown->place = 0;
                }
                break;
            }
            break;
        case ELEPHANT_1:
        case ELEPHANT_2:
        case RARE(ELEPHANT_1):
        case RARE(ELEPHANT_2):
            if (shown->animal == ELEPHANT_2)
                photo_draw_animal(shown, &photo_elephant_2_sprite);
            else if (shown->animal == RARE(ELEPHANT_2))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            else if (shown->animal == ELEPHANT_1)
                photo_draw_animal(shown, &photo_elephant_1_sprite);
            else
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 1;
                        shown->step = 2;
                        if (photo_rounds > 5)
                            shown->place = 0;
                    } else
                        shown->place = 0;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case LLAMA:
        case RARE(LLAMA):
            if (shown->animal == LLAMA)
                photo_draw_animal(shown, &photo_llama_sprite);
            else
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->frame = 2;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 0;
                        shown->step = 2;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0)
                    shown->place = 0;
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 0;
                    if (++shown->frame > 4) {
                        shown->frame = 3;
                        if (++shown->step > 7)
                            shown->place = 0;
                    }
                }
                break;
            }
            break;
        case LYNX_1:
        case LYNX_2:
        case RARE(LYNX_1):
        case RARE(LYNX_2):
            if (shown->animal == LYNX_1 || shown->animal == RARE(LYNX_1)) {
                photo_draw_animal(shown, &photo_lynx_1_sprite);
                if (shown->animal == RARE(LYNX_1))
                    photo_draw_animal(shown, &photo_bonus_animal_sprite);
            } else {
                photo_draw_animal(shown, &photo_lynx_2_sprite);
                if (shown->animal == RARE(LYNX_2))
                    photo_draw_animal(shown, &photo_bonus_animal_sprite);
            }
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 4)
                        shown->step = 5;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && photo_rounds > 5)
                        shown->place = 0;
                    else if (shown->step == 3) {
                        shown->frame = 0;
                        shown->step = 4;
                    } else if (shown->step == 5)
                        shown->place = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step++;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case RHINOCEROS_1:
        case RHINOCEROS_2:
        case RARE(RHINOCEROS_1):
        case RARE(RHINOCEROS_2):
            if (shown->animal == RHINOCEROS_1 || shown->animal == RARE(RHINOCEROS_1)) {
                photo_draw_animal(shown, &photo_rhinoceros_1_sprite);
                if (shown->animal == RARE(RHINOCEROS_1))
                    photo_draw_animal(shown, &photo_bonus_animal_sprite);
            } else {
                photo_draw_animal(shown, &photo_rhinoceros_2_sprite);
                if (shown->animal == RARE(RHINOCEROS_2))
                    photo_draw_animal(shown, &photo_bonus_animal_sprite);
            }
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 0)
                        shown->frame = 1;
                    else
                        shown->place = 0;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && photo_rounds > 5)
                        shown->place = 0;
                    else if (shown->step == 2) {
                        shown->step = 0;
                        shown->frame = 0;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case TIGER_1:
        case TIGER_2:
        case MOOSE_1:
        case MOOSE_2:
        case RARE(TIGER_1):
        case RARE(TIGER_2):
        case RARE(MOOSE_1):
        case RARE(MOOSE_2):
            if (shown->animal == TIGER_2)
                photo_draw_animal(shown, &photo_tiger_2_sprite);
            else if (shown->animal == RARE(TIGER_2))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            else if (shown->animal == TIGER_1)
                photo_draw_animal(shown, &photo_tiger_1_sprite);
            else if (shown->animal == RARE(TIGER_1))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            else if (shown->animal == MOOSE_1)
                photo_draw_animal(shown, &photo_moose_1_sprite);
            else if (shown->animal == RARE(MOOSE_1))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            else if (shown->animal == MOOSE_2)
                photo_draw_animal(shown, &photo_moose_2_sprite);
            else
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->place = 0;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && photo_rounds > 5)
                        shown->place = 0;
                    else if (shown->step == 2)
                        shown->frame = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case ZEBRA_1:
        case ZEBRA_2:
        case RARE(ZEBRA_1):
        case RARE(ZEBRA_2):
            if (shown->animal == ZEBRA_2)
                photo_draw_animal(shown, &photo_zebra_2_sprite);
            else if (shown->animal == RARE(ZEBRA_2))
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            else if (shown->animal == ZEBRA_1)
                photo_draw_animal(shown, &photo_zebra_1_sprite);
            else
                photo_draw_animal(shown, &photo_bonus_animal_sprite);
            photo_draw_foreground(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    if (shown->step == 2 && photo_rounds > 5)
                        shown->place = 0;
                    shown->ticks = 1;
                    shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 1;
                        shown->step = 2;
                    } else
                        shown->place = 0;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        default:
            break;
        }
    }
}

photo_draw_animal(shown, sprite)
struct ShownAnimal *shown;
struct Sprite *sprite;
{
    int x;
    int y;

    switch (shown->place) {
    case 1:
        x = 8;
        y = 80 - shown->anchor_y;
        break;
    case 2:
        x = 14;
        y = 108 - shown->anchor_y;
        break;
    case 3:
        x = 44;
        y = 124 - shown->anchor_y;
        break;
    case 4:
        x = 78 - shown->anchor_x;
        y = 124 - shown->anchor_y;
        break;
    case 5:
        x = 140;
        y = 106 - shown->anchor_y;
        break;
    case 6:
        x = 146;
        y = 64 - shown->anchor_y;
        break;
    case 7:
        x = 144;
        y = 106 - shown->anchor_y;
        break;
    case 8:
        x = 206 - shown->anchor_x;
        y = 106 - shown->anchor_y;
        break;
    case 9:
        x = 271 - shown->anchor_x;
        y = 121 - shown->anchor_y;
        break;
    case 10:
        x = 272;
        y = 70 - shown->anchor_y;
        break;
    case 11:
        x = 232;
        y = 121 - shown->anchor_y;
        break;
    case 12:
        x = 217;
        y = 151 - shown->anchor_y;
        break;
    case 13:
        x = 240;
        y = 36;
        break;
    case 14:
        x = 0;
        y = 176 - shown->anchor_y;
        break;
    default:
        x = 100;
        y = 100;
        break;
    }
    sprite->frame = shown->frame;
    sprite->x = x;
    sprite->y = y;
    draw_masked_sprite(sprite);
}

/* The plants before a place cover the animal again. */
photo_draw_foreground(place)
char place;
{
    long unused;
    long unused_too;

    switch (place) {
    case 1:
        draw_masked_sprite(&photo_foreground_1_sprite);
        break;
    case 2:
        draw_masked_sprite(&photo_foreground_2_sprite);
        break;
    case 4:
        draw_masked_sprite(&photo_foreground_4_sprite);
    case 3:
        draw_masked_sprite(&photo_foreground_3_sprite);
        break;
    case 5:
        draw_masked_sprite(&photo_foreground_5_sprite);
    case 7:
        draw_masked_sprite(&photo_foreground_7_sprite);
        break;
    case 6:
        draw_masked_sprite(&photo_foreground_6_sprite);
        break;
    case 8:
        draw_masked_sprite(&photo_foreground_8_sprite);
        draw_masked_sprite(&photo_foreground_7_sprite);
        break;
    case 9:
        draw_masked_sprite(&photo_foreground_9_sprite);
    case 11:
        draw_masked_sprite(&photo_foreground_11_sprite);
        break;
    case 10:
        draw_masked_sprite(&photo_foreground_10_sprite);
        break;
    case 12:
        draw_masked_sprite(&photo_foreground_12_sprite);
        break;
    case 13:
        draw_masked_sprite(&photo_foreground_13_sprite);
        break;
    default:
        break;
    }
}

/* Nothing comes when the animal chosen does not fit the place chosen. In the easy game an animal waits longer
 * on a side Webby does not aim at. */
photo_new_animal(side)
char side;
{
    unsigned animal;
    int place;
    register struct ShownAnimal *shown;

    for (;;) {
        if ((unsigned)next_random_number() % 100 < photo_rare_chance)
            animal = photo_rare_animal;
        else
            animal = photo_animals[(unsigned)next_random_number() % 6];
        if (!side) {
            place = (unsigned)next_random_number() % 5;
            if (PLACES_OF(animal) & photo_place_bits[place]) {
                if (place == 4)
                    place = 13;
                shown = photo_shown_animals;
                shown->place = place + 1;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!difficulty_level && photo_aim)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = photo_animal_facts[animal - 14].anchor_x;
                shown->anchor_y = photo_animal_facts[animal - 14].anchor_y;
                play_sound(103);
                break;
            }
            break;
        }
        if (side == 1) {
            place = (int)next_random_number() & 3;
            if (PLACES_OF(animal) & photo_place_bits[place + 5]) {
                shown = &photo_shown_animals[1];
                shown->place = place + 5;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!difficulty_level && photo_aim != AIM_AHEAD)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = photo_animal_facts[animal - 14].anchor_x;
                shown->anchor_y = photo_animal_facts[animal - 14].anchor_y;
                play_sound(105);
                break;
            }
            break;
        }
        if (side == 2) {
            place = (unsigned)next_random_number() % 5;
            if (PLACES_OF(animal) & photo_place_bits[place + 9]) {
                shown = &photo_shown_animals[2];
                shown->place = place + 9;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!difficulty_level && photo_aim != AIM_RIGHT)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = photo_animal_facts[animal - 14].anchor_x;
                shown->anchor_y = photo_animal_facts[animal - 14].anchor_y;
                play_sound(104);
                break;
            }
            break;
        }
    }
}

show_out_of_memory()
{
    draw_text(8, 8, "OUT OF MEMORY", 15, 0);
    switch_display_buffer();
    Delay(150L);
    shutdown_av("Out of Memory");
}
