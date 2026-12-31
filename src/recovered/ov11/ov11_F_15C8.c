/* ov11_F_15C8 candidate (worker v9; unread struct spans renamed neutrally). */
struct Descriptor { long object; int word4; int type; int word8; int word10; int dy; int dx; };
struct Controller { int x; int y; char f4[48]; char state; };
struct Object { char f0[52]; char state; };
struct Header { int count; char *data; };
extern int jg_level_finished;
extern int jg_level_number;
extern struct Header *jg_level_record;
extern char jg_level_text[1];
extern int jg_level_text_length; extern int jg_full_redraw_countdown; extern int jg_camera_x; extern int G_h01_8A40; extern int jg_camera_is_scrolling;
extern long archive_image_bitmap; extern long arc_file; extern long jg_saved_arc_file;
extern long jg_nephew_narrow_sprite; extern long jg_nephew_wide_sprite; extern long jg_nephew_action_sprite;
extern long jg_foliage_sprite; extern long jg_platform_sprite; extern long jg_monkey_sprite; extern long jg_twig_sprite; extern long jg_snake_sprite;
extern long jg_coconut_sprite; extern long jg_hippo_sprite; extern long jg_treasure_sprite; extern long jg_water_effect_sprite; extern long jg_bird_sprite;
extern long jg_diamond_sprite; extern long jg_life_cap_sprite; extern long jg_day_calendar_sprite; extern long jg_money_panel_sprite;
extern long jg_splash_sprite; extern long jg_tree_bitmap;
extern struct Descriptor jg_player_move_right_descriptors[10]; extern struct Descriptor jg_player_move_left_descriptors[10]; extern struct Descriptor jg_player_state_4_right_descriptors[8];
extern struct Descriptor jg_player_state_4_left_descriptors[8]; extern struct Descriptor jg_player_state_10_right_descriptors[3]; extern struct Descriptor jg_player_state_10_left_descriptors[3];
extern struct Descriptor jg_player_state_12_descriptors[7]; extern struct Descriptor jg_player_state_13_descriptors[7]; extern struct Descriptor jg_player_state_5_descriptors[5];
extern struct Descriptor jg_player_state_3_right_descriptors[9]; extern struct Descriptor jg_player_state_17_descriptors[2]; extern struct Descriptor jg_player_state_16_descriptors[2];
extern struct Descriptor jg_player_state_18_right_descriptors[5]; extern struct Descriptor jg_player_state_18_left_descriptors[5]; extern struct Descriptor jg_player_state_19_descriptors[3];
extern struct Descriptor jg_player_state_14_descriptors[1]; extern struct Descriptor jg_player_state_6_descriptors[5]; extern struct Descriptor jg_player_state_20_descriptors[7];
extern struct Descriptor jg_player_state_21_descriptors[7]; extern struct Descriptor jg_platform_animation_descriptors[6];
extern long request_disk(); extern long Open(); extern int arc_read_index(); extern long LoadIT();
extern int report_loader_error(); extern int free_text_block(); extern int free_archive_bitmap();
extern int jg_parse_l_section_records(); extern int jg_parse_grid_and_platform_sections(); extern int jg_parse_p_section(); extern int jg_parse_s_section();
extern int jg_parse_moving_object_sections(); extern int jg_parse_m_section(); extern int jg_parse_x_section(); extern int jg_parse_f_section(); extern int jg_initialize_scrolling_scene();

recovered(arg)
int arg;
{
    int i;

    jg_camera_x = 0;
    G_h01_8A40 = 0;
    jg_camera_is_scrolling = 0;
    jg_full_redraw_countdown = 3;
    jg_level_finished = 0;
    if (arg) {
        jg_saved_arc_file = arc_file;
        request_disk(2);
        arc_file = Open("DT2:jg.arc", 1005L);
        arc_read_index(arc_file);
        if (jg_level_number == 0)
            jg_level_record = (struct Header *)LoadIT(1, 0L);
        else if (jg_level_number == 1)
            jg_level_record = (struct Header *)LoadIT(2, 0L);
        else
            jg_level_record = (struct Header *)LoadIT(3, 0L);
        jg_level_text_length = jg_level_record->count;
        if (jg_level_text_length > 4000)
            report_loader_error(0x8A4);
        for (i = 0; i < jg_level_text_length; i++)
            jg_level_text[i] = jg_level_record->data[i];
        free_text_block(jg_level_record);
        jg_parse_l_section_records(jg_level_text);
        jg_parse_grid_and_platform_sections(jg_level_text);
        jg_parse_p_section(jg_level_text);
        jg_parse_s_section(jg_level_text);
        jg_parse_moving_object_sections(jg_level_text);
        jg_parse_m_section(jg_level_text);
        jg_parse_x_section(jg_level_text);
        jg_parse_f_section(jg_level_text);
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
        ((struct Object *)jg_diamond_sprite)->state = 0;
        jg_life_cap_sprite = LoadIT(20, 0L);
        jg_day_calendar_sprite = LoadIT(21, 0L);
        jg_money_panel_sprite = LoadIT(22, 0L);
        *(int *)jg_day_calendar_sprite = 8;
        *((int *)jg_day_calendar_sprite + 1) = 0xb2;
        ((struct Object *)jg_day_calendar_sprite)->state = 0;
        *(int *)jg_money_panel_sprite = 0x28;
        *((int *)jg_money_panel_sprite + 1) = 0xb1;
        ((struct Object *)jg_money_panel_sprite)->state = 0;
        for (i = 0; i < 5; i++) {
            jg_player_state_5_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_5_descriptors[0].word4 = 0x14;
        jg_player_state_5_descriptors[1].word4 = 0x18;
        for (i = 0; i < 10; i++) {
            jg_player_move_right_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_move_right_descriptors[0].object = jg_nephew_narrow_sprite;
        jg_player_move_right_descriptors[0].word4 = 0;
        jg_player_move_right_descriptors[0].dy = 0x10;
        jg_player_move_right_descriptors[1].word4 = 0x1;
        jg_player_move_right_descriptors[2].word4 = 0x2;
        jg_player_move_right_descriptors[3].word4 = 0x3;
        jg_player_move_right_descriptors[4].word4 = 0x4;
        jg_player_move_right_descriptors[5].word4 = 0x5;
        jg_player_move_right_descriptors[5].dy = 0x10;
        jg_player_move_right_descriptors[6].word4 = 0x6;
        jg_player_move_right_descriptors[7].word4 = 0x7;
        jg_player_move_right_descriptors[8].word4 = 0x8;
        jg_player_move_right_descriptors[9].word4 = 0x9;
        for (i = 0; i < 10; i++) {
            jg_player_move_left_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_move_left_descriptors[0].object = jg_nephew_narrow_sprite;
        jg_player_move_left_descriptors[0].word4 = 0xa;
        jg_player_move_left_descriptors[0].dy = 0xfff0;
        jg_player_move_left_descriptors[1].word4 = 0xb;
        jg_player_move_left_descriptors[2].word4 = 0xc;
        jg_player_move_left_descriptors[3].word4 = 0xd;
        jg_player_move_left_descriptors[4].word4 = 0xe;
        jg_player_move_left_descriptors[5].word4 = 0xf;
        jg_player_move_left_descriptors[5].dy = 0xfff0;
        jg_player_move_left_descriptors[6].word4 = 0x10;
        jg_player_move_left_descriptors[7].word4 = 0x11;
        jg_player_move_left_descriptors[8].word4 = 0x12;
        jg_player_move_left_descriptors[9].word4 = 0x13;
        for (i = 0; i < 8; i++) {
            jg_player_state_4_right_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_4_right_descriptors[0].word4 = 0x15;
        jg_player_state_4_right_descriptors[0].dy = 0xa;
        jg_player_state_4_right_descriptors[0].dx = 0;
        jg_player_state_4_right_descriptors[1].word4 = 0x14;
        jg_player_state_4_right_descriptors[1].dy = 0x2;
        jg_player_state_4_right_descriptors[1].dx = 0xfff4;
        jg_player_state_4_right_descriptors[2].word4 = 0x7;
        jg_player_state_4_right_descriptors[2].dy = 0x2;
        jg_player_state_4_right_descriptors[2].dx = 0xc;
        jg_player_state_4_right_descriptors[2].object = jg_nephew_action_sprite;
        jg_player_state_4_right_descriptors[3].word4 = 0x7;
        jg_player_state_4_right_descriptors[3].dy = 0x2;
        jg_player_state_4_right_descriptors[3].dx = 0x8;
        jg_player_state_4_right_descriptors[3].object = jg_nephew_action_sprite;
        jg_player_state_4_right_descriptors[4].word4 = 0x7;
        jg_player_state_4_right_descriptors[4].dy = 0x2;
        jg_player_state_4_right_descriptors[4].dx = 0xa;
        jg_player_state_4_right_descriptors[4].object = jg_nephew_action_sprite;
        jg_player_state_4_right_descriptors[5].word4 = 0x7;
        jg_player_state_4_right_descriptors[5].dy = 0x2;
        jg_player_state_4_right_descriptors[5].dx = 0xe;
        jg_player_state_4_right_descriptors[5].object = jg_nephew_action_sprite;
        jg_player_state_4_right_descriptors[6].word4 = 0x15;
        jg_player_state_4_right_descriptors[6].dy = 0xa;
        jg_player_state_4_right_descriptors[6].dx = 0;
        jg_player_state_4_right_descriptors[7].word4 = 0x14;
        jg_player_state_4_right_descriptors[7].dy = 0xfff6;
        jg_player_state_4_right_descriptors[7].dx = 0;
        for (i = 0; i < 8; i++) {
            jg_player_state_4_left_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_4_left_descriptors[0].word4 = 0x19;
        jg_player_state_4_left_descriptors[0].dy = 0xfff6;
        jg_player_state_4_left_descriptors[0].dx = 0;
        jg_player_state_4_left_descriptors[1].word4 = 0x18;
        jg_player_state_4_left_descriptors[1].dy = 0xfffe;
        jg_player_state_4_left_descriptors[1].dx = 0xfff4;
        jg_player_state_4_left_descriptors[2].word4 = 0x3;
        jg_player_state_4_left_descriptors[2].dy = 0xfffe;
        jg_player_state_4_left_descriptors[2].dx = 0xc;
        jg_player_state_4_left_descriptors[2].object = jg_nephew_action_sprite;
        jg_player_state_4_left_descriptors[3].word4 = 0x3;
        jg_player_state_4_left_descriptors[3].dy = 0xfffe;
        jg_player_state_4_left_descriptors[3].dx = 0x8;
        jg_player_state_4_left_descriptors[3].object = jg_nephew_action_sprite;
        jg_player_state_4_left_descriptors[4].word4 = 0x3;
        jg_player_state_4_left_descriptors[4].dy = 0xfffe;
        jg_player_state_4_left_descriptors[4].dx = 0xa;
        jg_player_state_4_left_descriptors[4].object = jg_nephew_action_sprite;
        jg_player_state_4_left_descriptors[5].word4 = 0x3;
        jg_player_state_4_left_descriptors[5].dy = 0xfffe;
        jg_player_state_4_left_descriptors[5].dx = 0xe;
        jg_player_state_4_left_descriptors[5].object = jg_nephew_action_sprite;
        jg_player_state_4_left_descriptors[6].word4 = 0x19;
        jg_player_state_4_left_descriptors[6].dy = 0xfff6;
        jg_player_state_4_left_descriptors[6].dx = 0;
        jg_player_state_4_left_descriptors[7].word4 = 0x18;
        jg_player_state_4_left_descriptors[7].dy = 0xa;
        jg_player_state_4_left_descriptors[7].dx = 0;
        for (i = 0; i < 3; i++) {
            jg_player_state_10_right_descriptors[i].object = jg_nephew_narrow_sprite;
            jg_player_state_10_left_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_10_right_descriptors[0].word4 = 0x15;
        jg_player_state_10_right_descriptors[0].dy = 0x10;
        jg_player_state_10_right_descriptors[1].word4 = 0x16;
        jg_player_state_10_right_descriptors[1].dy = 0;
        jg_player_state_10_right_descriptors[1].type = 0x7;
        jg_player_state_10_right_descriptors[2].word4 = 0x14;
        jg_player_state_10_right_descriptors[2].dy = 0xfff0;
        jg_player_state_10_left_descriptors[0].word4 = 0x19;
        jg_player_state_10_left_descriptors[0].dy = 0xfff0;
        jg_player_state_10_left_descriptors[1].word4 = 0x1a;
        jg_player_state_10_left_descriptors[1].dy = 0;
        jg_player_state_10_left_descriptors[1].type = 0x7;
        jg_player_state_10_left_descriptors[2].word4 = 0x18;
        jg_player_state_10_left_descriptors[2].dy = 0x10;
        for (i = 0; i < 7; i++) {
            jg_player_state_12_descriptors[i].object = jg_nephew_wide_sprite;
        }
        jg_player_state_12_descriptors[0].word4 = 0x4;
        jg_player_state_12_descriptors[0].dx = 0xfff8;
        jg_player_state_12_descriptors[1].word4 = 0x5;
        jg_player_state_12_descriptors[1].dx = 0xfff4;
        jg_player_state_12_descriptors[2].word4 = 0x6;
        jg_player_state_12_descriptors[2].dx = 0xfff8;
        jg_player_state_12_descriptors[3].word4 = 0x7;
        jg_player_state_12_descriptors[3].dx = 0xfffa;
        jg_player_state_12_descriptors[4].word4 = 0x8;
        jg_player_state_12_descriptors[4].dx = 0;
        jg_player_state_12_descriptors[5].word4 = 0x7;
        jg_player_state_12_descriptors[5].dx = 0;
        jg_player_state_12_descriptors[6].word4 = 0x4;
        jg_player_state_12_descriptors[6].dx = 0xffeb;
        for (i = 0; i < 7; i++) {
            jg_player_state_13_descriptors[i].object = jg_nephew_wide_sprite;
        }
        jg_player_state_13_descriptors[0].word4 = 0x4;
        jg_player_state_13_descriptors[0].dx = 0x3;
        jg_player_state_13_descriptors[1].word4 = 0x7;
        jg_player_state_13_descriptors[1].dx = 0xe;
        jg_player_state_13_descriptors[2].word4 = 0x8;
        jg_player_state_13_descriptors[2].dx = 0;
        jg_player_state_13_descriptors[3].word4 = 0x7;
        jg_player_state_13_descriptors[3].dx = 0;
        jg_player_state_13_descriptors[4].word4 = 0x6;
        jg_player_state_13_descriptors[4].dx = 0x6;
        jg_player_state_13_descriptors[5].word4 = 0x5;
        jg_player_state_13_descriptors[5].dx = 0xa;
        jg_player_state_13_descriptors[6].word4 = 0x4;
        jg_player_state_13_descriptors[6].dx = 0x6;
        for (i = 0; i < 7; i++) {
            jg_player_state_20_descriptors[i].object = jg_nephew_wide_sprite;
        }
        jg_player_state_20_descriptors[0].word4 = 0x4;
        jg_player_state_20_descriptors[0].dx = 0xfff9;
        jg_player_state_20_descriptors[1].word4 = 0x5;
        jg_player_state_20_descriptors[1].dx = 0x3;
        jg_player_state_20_descriptors[2].word4 = 0x6;
        jg_player_state_20_descriptors[2].dx = 0xfff9;
        jg_player_state_20_descriptors[3].word4 = 0x7;
        jg_player_state_20_descriptors[3].dx = 0xfffa;
        jg_player_state_20_descriptors[4].word4 = 0x8;
        jg_player_state_20_descriptors[4].dx = 0;
        jg_player_state_20_descriptors[5].word4 = 0x7;
        jg_player_state_20_descriptors[5].dx = 0;
        jg_player_state_20_descriptors[6].word4 = 0x4;
        jg_player_state_20_descriptors[6].dx = 0xffea;
        for (i = 0; i < 7; i++) {
            jg_player_state_21_descriptors[i].object = jg_nephew_wide_sprite;
        }
        jg_player_state_21_descriptors[0].word4 = 0x4;
        jg_player_state_21_descriptors[0].dx = 0xfff9;
        jg_player_state_21_descriptors[1].word4 = 0x7;
        jg_player_state_21_descriptors[1].dx = 0x17;
        jg_player_state_21_descriptors[2].word4 = 0x8;
        jg_player_state_21_descriptors[2].dx = 0;
        jg_player_state_21_descriptors[3].word4 = 0x7;
        jg_player_state_21_descriptors[3].dx = 0;
        jg_player_state_21_descriptors[4].word4 = 0x6;
        jg_player_state_21_descriptors[4].dx = 0x6;
        jg_player_state_21_descriptors[5].word4 = 0x5;
        jg_player_state_21_descriptors[5].dx = 0x8;
        jg_player_state_21_descriptors[6].word4 = 0x4;
        jg_player_state_21_descriptors[6].dx = 0xfffc;
        for (i = 0; i < 9; i++) {
            jg_player_state_3_right_descriptors[i].object = jg_nephew_action_sprite;
        }
        jg_player_state_3_right_descriptors[0].word4 = 0x4;
        jg_player_state_3_right_descriptors[1].word4 = 0x5;
        jg_player_state_3_right_descriptors[2].word4 = 0;
        jg_player_state_3_right_descriptors[2].object = jg_nephew_wide_sprite;
        jg_player_state_3_right_descriptors[2].dy = 0x5;
        jg_player_state_3_right_descriptors[2].dx = 0xfff2;
        jg_player_state_3_right_descriptors[3].word4 = 0;
        jg_player_state_3_right_descriptors[3].object = jg_nephew_wide_sprite;
        jg_player_state_3_right_descriptors[3].dy = 0x5;
        jg_player_state_3_right_descriptors[3].dx = 0xfff4;
        jg_player_state_3_right_descriptors[4].word4 = 0;
        jg_player_state_3_right_descriptors[4].object = jg_nephew_wide_sprite;
        jg_player_state_3_right_descriptors[4].dy = 0x5;
        jg_player_state_3_right_descriptors[4].dx = 0xfff6;
        jg_player_state_3_right_descriptors[5].word4 = 0x7;
        jg_player_state_3_right_descriptors[5].dy = 0x5;
        jg_player_state_3_right_descriptors[5].dx = 0xfff8;
        jg_player_state_3_right_descriptors[6].word4 = 0x7;
        jg_player_state_3_right_descriptors[6].dy = 0x5;
        jg_player_state_3_right_descriptors[6].dx = 0x2;
        jg_player_state_3_right_descriptors[7].word4 = 0x6;
        jg_player_state_3_right_descriptors[7].dy = 0xd;
        jg_player_state_3_right_descriptors[7].dx = 0x3;
        jg_player_state_3_right_descriptors[8].word4 = 0x14;
        jg_player_state_3_right_descriptors[8].object = jg_nephew_narrow_sprite;
        jg_player_state_3_right_descriptors[8].dy = 0xfff6;
        jg_player_state_3_right_descriptors[8].dx = 0x4;
        jg_player_state_14_descriptors[0].object = jg_nephew_wide_sprite;
        jg_player_state_14_descriptors[0].word4 = 0x9;
        jg_player_state_14_descriptors[0].type = 0x5;
        jg_player_state_17_descriptors[0].object = jg_nephew_action_sprite;
        jg_player_state_17_descriptors[0].word4 = 0x5;
        jg_player_state_17_descriptors[1].object = jg_nephew_wide_sprite;
        jg_player_state_17_descriptors[1].word4 = 0;
        jg_player_state_17_descriptors[1].dy = 0x4;
        jg_player_state_17_descriptors[1].dx = 0xfff9;
        jg_player_state_16_descriptors[0].object = jg_nephew_action_sprite;
        jg_player_state_16_descriptors[0].word4 = 0x1;
        jg_player_state_16_descriptors[1].object = jg_nephew_wide_sprite;
        jg_player_state_16_descriptors[1].word4 = 0x2;
        jg_player_state_16_descriptors[1].dy = 0xfffc;
        jg_player_state_16_descriptors[1].dx = 0xfff9;
        for (i = 0; i < 5; i++) {
            jg_player_state_18_left_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_18_left_descriptors[0].word4 = 0x15;
        jg_player_state_18_left_descriptors[0].dy = 0xe;
        jg_player_state_18_left_descriptors[1].word4 = 0x4;
        jg_player_state_18_left_descriptors[1].dy = 0xfff8;
        jg_player_state_18_left_descriptors[1].object = jg_nephew_action_sprite;
        jg_player_state_18_left_descriptors[2].word4 = 0x7;
        jg_player_state_18_left_descriptors[2].type = 0x8;
        jg_player_state_18_left_descriptors[2].dx = 0xffe8;
        jg_player_state_18_left_descriptors[2].dy = 0xfff8;
        jg_player_state_18_left_descriptors[2].object = jg_nephew_action_sprite;
        jg_player_state_18_left_descriptors[3].word4 = 0x4;
        jg_player_state_18_left_descriptors[3].dy = 0x8;
        jg_player_state_18_left_descriptors[3].dx = 0x18;
        jg_player_state_18_left_descriptors[3].object = jg_nephew_action_sprite;
        jg_player_state_18_left_descriptors[4].word4 = 0x15;
        jg_player_state_18_left_descriptors[4].dy = 0x8;
        for (i = 0; i < 5; i++) {
            jg_player_state_18_right_descriptors[i].object = jg_nephew_narrow_sprite;
        }
        jg_player_state_18_right_descriptors[0].word4 = 0x19;
        jg_player_state_18_right_descriptors[0].dy = 0xfff2;
        jg_player_state_18_right_descriptors[1].word4 = 0;
        jg_player_state_18_right_descriptors[1].dy = 0x8;
        jg_player_state_18_right_descriptors[1].object = jg_nephew_action_sprite;
        jg_player_state_18_right_descriptors[2].word4 = 0x3;
        jg_player_state_18_right_descriptors[2].type = 0x8;
        jg_player_state_18_right_descriptors[2].dx = 0xffe8;
        jg_player_state_18_right_descriptors[2].dy = 0x6;
        jg_player_state_18_right_descriptors[2].object = jg_nephew_action_sprite;
        jg_player_state_18_right_descriptors[3].word4 = 0;
        jg_player_state_18_right_descriptors[3].dy = 0xfffa;
        jg_player_state_18_right_descriptors[3].dx = 0x18;
        jg_player_state_18_right_descriptors[3].object = jg_nephew_action_sprite;
        jg_player_state_18_right_descriptors[4].word4 = 0x19;
        jg_player_state_18_right_descriptors[4].dy = 0xfff8;
        for (i = 0; i < 3; i++) {
            jg_player_state_19_descriptors[i].object = jg_nephew_wide_sprite;
        }
        jg_player_state_19_descriptors[0].word4 = 0x4;
        jg_player_state_19_descriptors[0].dx = 0xfff8;
        jg_player_state_19_descriptors[1].word4 = 0x5;
        jg_player_state_19_descriptors[2].word4 = 0x4;
        for (i = 0; i < 5; i++) {
            jg_player_state_6_descriptors[i].object = jg_splash_sprite;
            jg_player_state_6_descriptors[i].type = 3;
        }
        jg_player_state_6_descriptors[0].word4 = 0;
        jg_player_state_6_descriptors[0].dy = 0xffe9;
        jg_player_state_6_descriptors[1].word4 = 0x1;
        jg_player_state_6_descriptors[2].word4 = 0x2;
        jg_player_state_6_descriptors[3].word4 = 0x3;
        jg_player_state_6_descriptors[4].word4 = 0x4;
        for (i = 0; i < 6; i++) {
            jg_platform_animation_descriptors[i].object = jg_platform_sprite;
            jg_platform_animation_descriptors[i].dx = -6;
        }
        jg_platform_animation_descriptors[0].word4 = 0;
        jg_platform_animation_descriptors[0].word8 = 0;
        jg_platform_animation_descriptors[0].type = 0x1;
        jg_platform_animation_descriptors[1].word4 = 0x1;
        jg_platform_animation_descriptors[1].word8 = 0xa;
        jg_platform_animation_descriptors[1].type = 0x1;
        jg_platform_animation_descriptors[2].word4 = 0x2;
        jg_platform_animation_descriptors[2].type = 0x4;
        jg_platform_animation_descriptors[2].word8 = 0x17;
        jg_platform_animation_descriptors[3].word4 = 0x1;
        jg_platform_animation_descriptors[3].type = 0x1;
        jg_platform_animation_descriptors[3].word8 = 0xa;
        jg_platform_animation_descriptors[4].word4 = 0;
        jg_platform_animation_descriptors[4].word8 = 0;
        jg_platform_animation_descriptors[4].type = 0x1;
        jg_platform_animation_descriptors[5].word4 = 0x3;
        jg_platform_animation_descriptors[5].type = 0x3;
        jg_platform_animation_descriptors[5].word8 = 0xfffc;
    }
}
