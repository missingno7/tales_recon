/* Worker haiku-fn-ov05_F_3B6C: structured candidate for ov05_F_3B6C (v1). */
struct Lookup { int index; int f2; };
struct Record { char b0[4]; int value; char rest[8]; };
struct Pos { int x; int y; };

extern int plane_course_segments;
extern int plane_course_segment_types[1][2];
extern struct Lookup plane_course_segment_objects[16];
extern struct Record plane_object_records[16];
extern char plane_course_has_storm;
extern char plane_course_has_radio_tower;
extern char plane_course_has_mountain;
extern char plane_course_has_saucer;
extern char plane_races_rival;
extern long plane_object_bitmaps[17];
extern struct Pos *flight_mountain_bitmap;
extern struct Pos *flight_radio_tower_bitmap;
extern char flight_shed_1_sprite;
extern char flight_shed_2_sprite;
extern char flight_cloud_sprites;
extern char G_h01_556A;
extern char flight_balloon_sprite;
extern char flight_balloon_basket_sprite;
extern char flight_balloon_throwing_basket_sprite;
extern char flight_rocket_sprite;
extern char flight_piano_sprite;
extern char flight_broken_piano_sprite;
extern char flight_refrigerator_sprite;
extern char flight_open_refrigerator_sprite;
extern char flight_anvil_sprite;
extern char flight_ten_ton_weight_sprite;
extern char flight_storm_cloud_sprites;
extern char G_h01_57F6;
extern char flight_small_lightning_sprite;
extern char flight_large_lightning_sprite;
extern char flight_saucer_sprite;
extern char flight_plane_in_beam_sprite;
extern char flight_saucer_beam_sprite;
extern char flight_whale_spout_1_sprite;
extern char flight_whale_spout_2_sprite;
extern char flight_whale_1_sprite;
extern char flight_whale_2_sprite;
extern char flight_whale_3_sprite;
extern char flight_barn_sprite;
extern char flight_power_lines_sprite;
extern char flight_crashed_plane_sprite;
extern char flight_crash_smoke_sprite;
extern char flight_explosion_sprite;
extern char flight_rocket_launcher_sprite;
extern char flight_water_splash_sprite;
extern char flight_rival_plane_sprite;
extern char flight_progress_rival_sprite;
extern char flight_wind_sock_sprite;
extern unsigned int next_random_number();
extern int request_disk();
extern long LoadIT();
extern int plane_generate_course_segment_types();
extern int plane_populate_course_objects();

recovered()
{
    unsigned int s2;
    int j;
    int cursor;
    int delta;
    unsigned int kind;
    unsigned int r;

    kind = 0;
    plane_course_has_storm = 0;
    plane_course_has_mountain = 0;
    plane_course_has_radio_tower = 0;
    plane_course_has_saucer = 0;
    for (j = 0; j < 130; j++) {
        plane_course_segment_objects[j].index = -1;
        plane_course_segment_types[j][0] = 0;
    }
    for (j = 0; j < 260; j++) {
        plane_object_records[j].b0[0] = -1;
        plane_object_records[j].rest[6] = -1;
    }
    cursor = 0;
    delta = plane_course_segments / 4;
    kind = next_random_number() % 100;
    if (kind < 8)
        kind = 7;
    else if (kind < 14)
        kind = 3;
    else if (kind < 18)
        kind = 1;
    else
        kind = 20;
    plane_generate_course_segment_types(delta, kind, &cursor);

    s2 = next_random_number() % 100;
    if (s2 < 33) {
        s2 = next_random_number() & 1;
        if (s2 == 1) {
            plane_generate_course_segment_types(delta, 21, &cursor);
            plane_generate_course_segment_types(delta, kind, &cursor);
        } else {
            plane_generate_course_segment_types(delta, kind, &cursor);
            plane_generate_course_segment_types(delta, 21, &cursor);
        }
        if (kind != 20) {
            kind = next_random_number() % 100;
            if (kind < 10)
                kind = 7;
            else if (kind < 20)
                kind = 3;
            else if (kind < 30)
                kind = 1;
            else
                kind = 20;
        }
        plane_generate_course_segment_types(delta, kind, &cursor);
    } else if (s2 < 66) {
        for (j = 0; j < 2; j++)
            plane_generate_course_segment_types(delta, 21, &cursor);
        plane_generate_course_segment_types(delta, kind, &cursor);
    } else {
        for (j = 0; j < 3; j++) {
            if (kind != 20 && j == 1) {
                r = next_random_number() % 100;
                if (r < 10)
                    r = 7;
                else if (kind < 20)
                    r = 3;
                else if (kind < 30)
                    r = 1;
                else
                    r = 20;
                plane_generate_course_segment_types(delta, r, &cursor);
            } else {
                plane_generate_course_segment_types(delta, kind, &cursor);
            }
        }
    }

    plane_course_segment_types[0][0] = 15;
    plane_course_segment_objects[0].f2 = 16;
    plane_course_segment_types[plane_course_segments - 1][0] = 15;
    plane_course_segment_types[plane_course_segments][0] = 16;

    for (j = 0; j < 17; j++)
        plane_object_bitmaps[j] = 0;
    request_disk(1);
    plane_object_bitmaps[0] = LoadIT(0, plane_object_bitmaps[0]);
    plane_object_bitmaps[1] = LoadIT(1, plane_object_bitmaps[1]);
    plane_object_bitmaps[2] = LoadIT(2, plane_object_bitmaps[2]);
    plane_object_bitmaps[3] = LoadIT(3, plane_object_bitmaps[3]);
    plane_object_bitmaps[4] = LoadIT(4, plane_object_bitmaps[4]);
    plane_object_bitmaps[5] = LoadIT(5, plane_object_bitmaps[5]);
    plane_object_bitmaps[6] = LoadIT(6, plane_object_bitmaps[6]);
    plane_object_bitmaps[7] = LoadIT(7, plane_object_bitmaps[7]);
    plane_object_bitmaps[8] = LoadIT(8, plane_object_bitmaps[8]);
    plane_object_bitmaps[9] = LoadIT(9, plane_object_bitmaps[9]);
    plane_object_bitmaps[10] = LoadIT(10, plane_object_bitmaps[10]);
    plane_object_bitmaps[11] = LoadIT(11, plane_object_bitmaps[11]);
    plane_object_bitmaps[12] = LoadIT(12, plane_object_bitmaps[12]);
    plane_object_bitmaps[13] = LoadIT(13, plane_object_bitmaps[13]);
    plane_object_bitmaps[14] = LoadIT(14, plane_object_bitmaps[14]);
    plane_object_bitmaps[15] = LoadIT(15, plane_object_bitmaps[15]);
    plane_object_bitmaps[16] = LoadIT(16, plane_object_bitmaps[16]);

    LoadIT(0x11, &flight_balloon_sprite);
    LoadIT(0x12, &flight_balloon_basket_sprite);
    LoadIT(0x13, &flight_balloon_throwing_basket_sprite);
    LoadIT(0x14, &flight_piano_sprite);
    LoadIT(0x15, &flight_broken_piano_sprite);
    LoadIT(0x16, &flight_refrigerator_sprite);
    LoadIT(0x17, &flight_open_refrigerator_sprite);
    LoadIT(0x18, &flight_anvil_sprite);
    LoadIT(0x19, &flight_ten_ton_weight_sprite);
    LoadIT(0x1a, &flight_shed_1_sprite);
    LoadIT(0x1b, &flight_shed_2_sprite);
    LoadIT(0x20, &flight_rocket_sprite);
    LoadIT(0x21, &flight_cloud_sprites);
    LoadIT(0x22, &G_h01_556A);

    flight_mountain_bitmap = 0;
    if ((s2 = next_random_number() % 6) == 0) {
        flight_mountain_bitmap = (struct Pos *)LoadIT(0x23, flight_mountain_bitmap);
        plane_course_has_mountain = 1;
    } else if (s2 == 1) {
        flight_mountain_bitmap = (struct Pos *)LoadIT(0x24, flight_mountain_bitmap);
        plane_course_has_mountain = 2;
    } else if (s2 == 2) {
        flight_mountain_bitmap = (struct Pos *)LoadIT(0x25, flight_mountain_bitmap);
        plane_course_has_mountain = 3;
    } else if (s2 == 3) {
        flight_mountain_bitmap = (struct Pos *)LoadIT(0x26, flight_mountain_bitmap);
        plane_course_has_mountain = 4;
    } else if (s2 == 4) {
        flight_mountain_bitmap = (struct Pos *)LoadIT(0x27, flight_mountain_bitmap);
        plane_course_has_mountain = 5;
    } else {
        flight_radio_tower_bitmap = 0;
        flight_radio_tower_bitmap = (struct Pos *)LoadIT(0x1c, flight_radio_tower_bitmap);
        plane_course_has_radio_tower = 1;
    }

    if (plane_races_rival != 0) {
        LoadIT(0x3b, &flight_rival_plane_sprite);
        LoadIT(0x3c, &flight_progress_rival_sprite);
    } else if (next_random_number() % 100 < 90) {
        if (plane_course_has_mountain != 3 && plane_course_has_mountain != 5 && plane_course_has_radio_tower == 0)
            LoadIT(0x28, &flight_storm_cloud_sprites);
        else
            LoadIT(0x29, &flight_storm_cloud_sprites);
        LoadIT(0x29, &G_h01_57F6);
        LoadIT(0x2a, &flight_small_lightning_sprite);
        LoadIT(0x2b, &flight_large_lightning_sprite);
        plane_course_has_storm = 1;
    } else if (plane_course_has_mountain != 3 && plane_course_has_mountain != 5 && plane_course_has_radio_tower == 0) {
        LoadIT(0x1d, &flight_saucer_sprite);
        LoadIT(0x1e, &flight_plane_in_beam_sprite);
        LoadIT(0x1f, &flight_saucer_beam_sprite);
        plane_course_has_saucer = 1;
    }

    LoadIT(0x2c, &flight_whale_spout_1_sprite);
    LoadIT(0x2d, &flight_whale_spout_2_sprite);
    LoadIT(0x2e, &flight_whale_1_sprite);
    LoadIT(0x2f, &flight_whale_2_sprite);
    LoadIT(0x30, &flight_whale_3_sprite);
    LoadIT(0x31, &flight_barn_sprite);
    LoadIT(0x34, &flight_power_lines_sprite);
    LoadIT(0x35, &flight_crashed_plane_sprite);
    LoadIT(0x36, &flight_crash_smoke_sprite);
    LoadIT(0x37, &flight_explosion_sprite);
    LoadIT(0x38, &flight_rocket_launcher_sprite);
    LoadIT(0x39, &flight_water_splash_sprite);
    LoadIT(0x3a, &flight_wind_sock_sprite);
    plane_populate_course_objects(plane_course_segments);
}
