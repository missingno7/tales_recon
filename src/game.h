/* What the modules of the game share. A function's compile unit contains only the declarations it
 * uses (tools/names.py), so adding one here changes nothing for the others. The grouping is ours.
 */

/* One poll of the input: a direction in the low bits, clockwise from up, and the fire button. */
#define DIRECTION 0x3f
#define UP 1
#define UP_RIGHT 2
#define RIGHT 3
#define DOWN_RIGHT 4
#define DOWN 5
#define DOWN_LEFT 6
#define LEFT 7
#define UP_LEFT 8
#define FIRE 0x80

/* Places. Below OFFICE they are the locations of the map; the rest are what the office leads to. */
#define LOCATIONS 35
#define OFFICE 35
#define MONEY_BIN 38
#define INVESTMENTS 39
#define CONTROL_CENTER 40

/* Sounds more than one scene plays. */
#define NO_SOUND 0
#define SCENE_CHANGE_SOUND 33
#define BUTTON_SOUND 36

/* A picture from an archive with a place on the screen. A frame is a part of the bitmap. */
struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};

struct Location {
    char name[30];
    int archive_record;
    int map_x, map_y;
    unsigned int scene;
    int treasure_id;
};

struct Treasure {
    int archive_record;
    int value;
    int purpose_unknown;
};

/* A company. An event is news about its price: expected first, then come true. */
#define COMPANIES 15
#define RISEN 1
#define FALLEN 2
#define EXPECTED_RISE 3
#define EXPECTED_FALL 4
#define EVENT_IS_OVER 5
#define EVENT 0x7f
#define IS_KNOWN 0x80

struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};

/* A text record of an archive. */
struct TextBlock {
    unsigned int length;
    char *text;
};

/* A place of this contest with the treasure that lies there. */
struct MapPlace {
    struct Location *location;
    struct Treasure *treasure;
    int purpose_unknown;
    char player_has_treasure, rival_has_treasure;
};

/* The names pair with BltBitMap(source, x, y, target, x, y, width, height, copy, all planes, 0). */
#define DRAW_BACKGROUND() \
    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define KEEP_SCREEN_AS_BACKGROUND() \
    BltBitMap(active_screen_bitmap, 0L, 0L, archive_image_bitmap, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    free_bitmap_planes(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
#define DRAW_LINE(x1, y1, x2, y2) \
    SetAPen(screen_rast_port, (long)*screen_foreground_pen); \
    Move(screen_rast_port, (long)(x1), (long)(y1)); \
    Draw(screen_rast_port, (long)(x2), (long)(y2))
#define WAIT_FOR_SOUND() while (audio_channel_0_stream != 0)

/* The contest. */
extern char difficulty_level;
extern char game_day;
extern char rival_day_counter;
extern char current_location;
extern char matter_transmitter_unlocked;
extern char matter_transmitter_selected;
extern char bombastium_location_index;
extern long total_money;
extern long minigame_cash_winnings;
extern long player_banked_cash;
extern long rival_banked_cash;
extern long rival_unbanked_treasure_value;
extern int money_bin_bonus_triggered;
extern struct MapPlace map_location_table[35];

/* The screen. */
extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern char *screen_foreground_pen;
extern char *palette_fade_target;
extern long palette_cycle_callback_index;
extern char palette_cycle_countdown_step;
extern char unread_scene_flag;
extern char invest_office_palette[1];
extern char invest_trade_confirmation_palette[1];
extern char map_palette[1];

/* Archives, sound and input. */
extern long arc_file;
extern long main_arc_file_handle;
extern long audio_channel_0_stream;
extern char keyboard_direction_input_enabled;
extern char input_fire_action_capture_enabled;
extern char input_fire_action_pending;

extern int request_disk();
extern int arc_read_index();
extern long LoadIT();
extern long copy_text_line();
extern int free_text_block();
extern int load_scene_graphic();
extern int free_bitmap_planes();
extern int free_bitmap();
extern int free_archive_bitmap();
extern int switch_display_buffer();
extern int copy_palette_to_copper_lists();
extern int copy_palette_to_color_map();
extern int fade_palette_to_target();
extern int fade_palette_to_black();
extern int draw_masked_sprite();
extern int draw_text();
extern int draw_decimal_value();
extern long squared_distance();
extern unsigned int next_random_number();
extern int seed_random();
extern int wait_for_fire_input();
extern int clear_input_direction_and_fire_state();
extern int poll_controller_and_keyboard_input();
extern int confirm_quit_game();
extern int play_sound();
extern int load_scene_sample_set();
extern int free_scene_sample_set();
extern int report_loader_error();
extern long allocate_memory_or_report();
extern int free_memory_checked();

/* The Amiga's own. */
extern int Delay();
extern int BltBitMap();
extern int SetRast();
extern int SetAPen();
extern int Move();
extern int Draw();
extern int WritePixel();
extern long Open();
extern long Read();
extern int Close();
extern int FreeSeg();
extern long open_library();
extern int free_memory();
extern int debug_printf();
extern int strlen();
extern int strcpy();
extern int strcat();
extern int sscanf();
