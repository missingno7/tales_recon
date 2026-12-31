/* Worker haiku-fn-ov05_F_467E: structured candidate for ov05_F_467E (v1). */
struct Item { char a; char pad[3]; int b; int unused; int c; int d; char e; char f; };
struct Lookup { int index; int pad; };
struct Record { char pad[4]; int value; char pad2[8]; };
struct Pos { int x; int y; };
struct Ent { int x; int y; char rest[50]; };
extern char difficulty_level;
extern int plane_course_segments;
extern int plane_course_segment_types[1][2];
extern struct Lookup plane_course_segment_objects[16];
extern struct Record plane_object_records[16];
extern char plane_course_has_storm;
extern char plane_course_has_radio_tower;
extern char plane_course_has_mountain;
extern char plane_course_has_saucer;
extern int flight_shed_1_sprite_frame_bytes_per_row;
extern int flight_shed_1_sprite_frame_rows;
extern int flight_shed_2_sprite_frame_bytes_per_row;
extern int flight_shed_2_sprite_frame_rows;
extern struct Ent flight_cloud_sprites_frame_bytes_per_row[2];
extern struct Ent flight_storm_cloud_sprites_frame_bytes_per_row[2];
extern struct Pos *flight_mountain_bitmap;
extern struct Pos *flight_radio_tower_bitmap;
extern int flight_balloon_sprite_frame_bytes_per_row;
extern int flight_balloon_sprite_frame_rows;
extern int flight_balloon_basket_sprite_frame_bytes_per_row;
extern int flight_balloon_basket_sprite_frame_rows;
extern int flight_rocket_sprite_frame_bytes_per_row;
extern int flight_rocket_sprite_frame_rows;
extern int flight_piano_sprite_frame_bytes_per_row;
extern int flight_piano_sprite_frame_rows;
extern int flight_refrigerator_sprite_frame_bytes_per_row;
extern int flight_refrigerator_sprite_frame_rows;
extern int flight_anvil_sprite_frame_bytes_per_row;
extern int flight_anvil_sprite_frame_rows;
extern int flight_ten_ton_weight_sprite_frame_bytes_per_row;
extern int flight_ten_ton_weight_sprite_frame_rows;
extern int flight_small_lightning_sprite_frame_bytes_per_row;
extern int flight_small_lightning_sprite_frame_rows;
extern int flight_large_lightning_sprite_frame_bytes_per_row;
extern int flight_large_lightning_sprite_frame_rows;
extern int flight_saucer_sprite_frame_bytes_per_row;
extern int flight_saucer_sprite_frame_rows;
extern int flight_saucer_beam_sprite_frame_bytes_per_row;
extern int flight_saucer_beam_sprite_frame_rows;
extern int flight_whale_spout_1_sprite_frame_bytes_per_row;
extern int flight_whale_spout_1_sprite_frame_rows;
extern int flight_whale_spout_2_sprite_frame_bytes_per_row;
extern int flight_whale_spout_2_sprite_frame_rows;
extern int flight_whale_1_sprite_frame_bytes_per_row;
extern int flight_whale_1_sprite_frame_rows;
extern int flight_barn_sprite_frame_bytes_per_row;
extern int flight_barn_sprite_frame_rows;
extern int flight_power_lines_sprite_frame_bytes_per_row;
extern int flight_power_lines_sprite_frame_rows;
extern int flight_rocket_launcher_sprite_frame_bytes_per_row;
extern int flight_rocket_launcher_sprite_frame_rows;
extern int flight_wind_sock_sprite_frame_bytes_per_row;
extern int flight_wind_sock_sprite_frame_rows;
extern unsigned int next_random_number();
extern int plane_append_object_record();
extern int plane_set_object_spawn_chances();

recovered(n)
int n;
{
    unsigned int i;
    unsigned int r;
    unsigned int side;
    int total;
    struct Item *rp;
    int count;
    unsigned int k;
    char pr0, pr1, pr2, pr3, pr4, pr5, pr6, pr7, pr8, pr9;
    char f1b, f1c, f1d, f1e, f1f, f20, f21, f22, f23, f24;
    int sh;

    total = 2;
    pr0 = 0; pr1 = 0; pr2 = 0; pr3 = 0; pr4 = 0;
    pr5 = 0; pr6 = 0; pr7 = 0; pr8 = 0; pr9 = 0;
    f1b = 0; f1c = 0; f1d = 0; f1e = 0; f1f = 0;
    f20 = 0; f21 = 0; f22 = 0; f23 = 0; f24 = 0;
    sh = 3;
    rp = (struct Item *)plane_object_records;
    plane_course_segment_objects[0].index = 0;
    plane_append_object_record(0, 0xb0 - flight_shed_1_sprite_frame_rows - 8, 0x1a, 0, flight_shed_1_sprite_frame_bytes_per_row << sh, flight_shed_1_sprite_frame_rows, rp++, &count);
    plane_append_object_record(0, 0xb0 - flight_wind_sock_sprite_frame_rows - 0x24, 0x3a, 0, flight_wind_sock_sprite_frame_bytes_per_row << sh, flight_wind_sock_sprite_frame_rows, rp++, &count);
    k = next_random_number();
    k &= 3;

    for (i = 2; (unsigned int)i <= (unsigned int)(n - 2) && total < 257; i++) {
        if (difficulty_level == 0 && i == 2) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       5, 0, 6, 2, 2, 4, 0, 0, 5, 5);
        } else if (difficulty_level == 0 && i == (n >> 1)) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       10, 0, 12, 2, 6, 5, 4, 10, 9, 8);
        } else if (difficulty_level == 1 && i == 2) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       20, 0, 12, 2, 6, 10, 8, 40, 25, 15);
        } else if (difficulty_level == 1 && i == (n >> 1)) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       40, 5, 22, 4, 10, 20, 13, 60, 40, 25);
        } else if (difficulty_level == 2 && i == 2) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       60, 10, 28, 6, 15, 35, 25, 80, 55, 35);
        } else if (difficulty_level == 2 && i == (n >> 1)) {
            plane_set_object_spawn_chances(&pr0, &pr1, &pr2, &pr3, &pr4, &pr5, &pr6, &pr7, &pr8, &pr9,
                       80, 20, 35, 10, 25, 50, 35, 100, 70, 45);
        }

        count = 0;
        k = next_random_number() % 6;

        if (plane_course_segment_types[i][0] == 11 && plane_course_has_mountain != 0 && f20 == 0
            && next_random_number() % 100 < pr0) {
            if (plane_course_segment_objects[i].index == -1)
                plane_course_segment_objects[i].index = total;
            f1c = 1;
            plane_append_object_record(i, 0xa0 - flight_mountain_bitmap->y, 0x23, 0, flight_mountain_bitmap->x << 3,
                       flight_mountain_bitmap->y, rp++, &count);
            if (plane_course_segment_types[i][0] < 10 && plane_course_segment_types[i][0] != 5 && plane_course_segment_types[i][0] != 6
                && next_random_number() % 100 < 40
                && (unsigned int)flight_mountain_bitmap->y > 0x50 && f1b == 0) {
                f1b = 1;
                plane_append_object_record(i, 0xb0 - flight_barn_sprite_frame_rows, 0x31, 0, flight_barn_sprite_frame_bytes_per_row << sh, flight_barn_sprite_frame_rows,
                           rp++, &count);
            }
            total += count;
            continue;
        }

        if (plane_course_segment_types[i][0] == 11) {
            plane_course_segment_types[i][0] = 8;
            if (plane_course_segment_types[i + 1][0] != 15)
                plane_course_segment_types[i + 1][0] = 0;
        }

        if (next_random_number() % 100 < pr1 && f24 == 0 && f1c == 0 && f1e == 0
            && f1b == 0 && f21 == 0 && f20 == 0 && f1d == 0 && f22 == 0 && f1f == 0
            && i > 5 && plane_course_segment_types[i - 1][0] != 11 && plane_course_has_saucer != 0) {
            f24 = 1;
            if (plane_course_segment_objects[i].index == -1)
                plane_course_segment_objects[i].index = total;
            plane_append_object_record(i, -10, 0x1d, 0, flight_saucer_sprite_frame_bytes_per_row << sh, flight_saucer_sprite_frame_rows, rp++, &count);
            plane_append_object_record(i, 0, 0x1f, 0, flight_saucer_beam_sprite_frame_bytes_per_row << sh, flight_saucer_beam_sprite_frame_rows, rp++, &count);
            if (plane_course_segment_types[i][0] < 11 && plane_course_segment_types[i][0] != 5 && plane_course_segment_types[i][0] != 6
                && plane_course_segment_types[i][0] != 7 && plane_course_segment_types[i][0] != 8
                && next_random_number() % 100 < 50 && f1b == 0) {
                f1b = 1;
                plane_append_object_record(i, 0xb0 - flight_barn_sprite_frame_rows, 0x31, 0, flight_barn_sprite_frame_bytes_per_row << sh, flight_barn_sprite_frame_rows,
                           rp++, &count);
                goto e3e;
            }
            if (next_random_number() % 100 < 35 && f20 == 0 && plane_course_segment_types[i][0] < 11) {
                f20 = 1;
                plane_append_object_record(i, 0xb0 - flight_power_lines_sprite_frame_rows, 0x34, 0, flight_power_lines_sprite_frame_bytes_per_row << sh, flight_power_lines_sprite_frame_rows,
                           rp++, &count);
            }
        e3e:
            total += count;
            continue;
        }

        r = next_random_number() % 100;
        if (r <= (unsigned int)pr2) {
            if (plane_course_segment_objects[i].index == -1)
                plane_course_segment_objects[i].index = total;
            side = (r & 1) ? 0 : 1;
            if (r > 18 && r < 30)
                r += 25;
            else if (r > 2 && r < 10)
                r -= 16;
            if (f23 > r - 10 && f23 < r + 10) {
                if (next_random_number() & 1)
                    r += 20;
                else
                    r -= 20;
            }
            f23 = (char)r;
            plane_append_object_record(i, r, 0x21, side, flight_cloud_sprites_frame_bytes_per_row[side].x << sh, flight_cloud_sprites_frame_bytes_per_row[side].y,
                       rp++, &count);
        } else if (r > (unsigned int)pr2 && r < (unsigned int)pr2 + (unsigned int)pr3 && plane_course_has_storm != 0) {
            if (plane_course_segment_objects[i].index == -1)
                plane_course_segment_objects[i].index = total;
            r = next_random_number() % 50;
            if (r > 10 && r < 40)
                r -= 20;
            side = (next_random_number() & 1) ? 0 : 1;
            plane_append_object_record(i, r, 0x28, side, flight_storm_cloud_sprites_frame_bytes_per_row[side].x << sh, flight_storm_cloud_sprites_frame_bytes_per_row[side].y,
                       rp++, &count);
            plane_append_object_record(i, flight_storm_cloud_sprites_frame_bytes_per_row[side].y + r - 16, 0x2a, 0, flight_small_lightning_sprite_frame_bytes_per_row << sh,
                       flight_small_lightning_sprite_frame_rows, rp++, &count);
            plane_append_object_record(i, flight_storm_cloud_sprites_frame_bytes_per_row[side].y + r - 16, 0x2b, 0, flight_large_lightning_sprite_frame_bytes_per_row << sh,
                       flight_large_lightning_sprite_frame_rows, rp++, &count);
            if (plane_course_segment_types[i][0] < 11 && plane_course_segment_types[i][0] != 5 && plane_course_segment_types[i][0] != 6
                && plane_course_segment_types[i][0] != 7 && plane_course_segment_types[i][0] != 8
                && next_random_number() % 100 < 20 && f20 == 0 && f1c == 0 && f1e == 0
                && f1b == 0) {
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                f1b = 1;
                plane_append_object_record(i, 0xb0 - flight_barn_sprite_frame_rows, 0x31, 0, flight_barn_sprite_frame_bytes_per_row << sh, flight_barn_sprite_frame_rows,
                           rp++, &count);
                goto t52b2;
            }
            if (plane_course_segment_types[i][0] < 11 && f20 == 0 && f1c == 0 && f1e == 0 && f1b == 0
                && next_random_number() % 100 < 40) {
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                f20 = 1;
                plane_append_object_record(i, 0xb0 - flight_power_lines_sprite_frame_rows, 0x34, 0, flight_power_lines_sprite_frame_bytes_per_row << sh, flight_power_lines_sprite_frame_rows,
                           rp++, &count);
            }
        t52b2:
            total += count;
            continue;
        }

        if (plane_course_segment_types[i][0] == 12 && next_random_number() % 100 < pr4
            && f1f == 0 && f1d == 0) {
            f1f = 1;
            if (plane_course_segment_objects[i].index == -1)
                plane_course_segment_objects[i].index = total;
            plane_append_object_record(i, 0x8b, 0x2e, 0, flight_whale_1_sprite_frame_bytes_per_row << sh, flight_whale_1_sprite_frame_rows, rp++, &count);
            plane_append_object_record(i, 0x8b - flight_whale_spout_1_sprite_frame_rows, 0x2c, 0, flight_whale_spout_1_sprite_frame_bytes_per_row << sh, flight_whale_spout_1_sprite_frame_rows,
                       rp++, &count);
            plane_append_object_record(i, 0x8b - flight_whale_spout_2_sprite_frame_rows, 0x2d, 0, flight_whale_spout_2_sprite_frame_bytes_per_row << sh, flight_whale_spout_2_sprite_frame_rows,
                       rp++, &count);
            total += count;
            continue;
        }

        switch (k) {
        case 0:
            if (plane_course_segment_types[i][0] < 11 && next_random_number() % 100 < pr5
                && f20 == 0 && f1c == 0 && f1e == 0 && f1b == 0) {
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                f20 = 1;
                plane_append_object_record(i, 0xb0 - flight_power_lines_sprite_frame_rows, 0x34, 0, flight_power_lines_sprite_frame_bytes_per_row << sh, flight_power_lines_sprite_frame_rows,
                           rp++, &count);
                total += count;
                continue;
            }
            break;
        case 1:
        case 2:
            if (plane_course_segment_types[i][0] < 12 && next_random_number() % 100 < pr6
                && f22 == 0 && f1b == 0) {
                f22 = 1;
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                plane_append_object_record(i, 0xa0 - flight_rocket_launcher_sprite_frame_rows + 4, 0x38, 2, flight_rocket_launcher_sprite_frame_bytes_per_row << sh, flight_rocket_launcher_sprite_frame_rows,
                           rp++, &count);
                plane_append_object_record(i, 0xa0 - flight_rocket_sprite_frame_rows + 4, 0x20, 0, flight_rocket_sprite_frame_bytes_per_row << sh, flight_rocket_sprite_frame_rows,
                           rp++, &count);
                total += count;
                continue;
            }
            break;
        case 3:
            if (plane_course_segment_types[i][0] == 0 && plane_course_has_radio_tower != 0
                && next_random_number() % 100 < pr7
                && f1e == 0 && f1c == 0 && f20 == 0 && f1b == 0 && f1d == 0) {
                f1e = 1;
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                plane_append_object_record(i, 0xa0 - flight_radio_tower_bitmap->y + 1, 0x1c, 0, flight_radio_tower_bitmap->x << 3,
                           flight_radio_tower_bitmap->y, rp++, &count);
                total += count;
                continue;
            }
            break;
        case 4:
            if (next_random_number() % 100 < pr8 && f1d == 0 && f1e == 0 && f1c == 0) {
                f1d = 1;
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                if (next_random_number() & 1)
                    r = 0;
                plane_append_object_record(i, r, 0x11, 0, flight_balloon_sprite_frame_bytes_per_row << sh, flight_balloon_sprite_frame_rows, rp++, &count);
                plane_append_object_record(i, r + flight_balloon_sprite_frame_rows, 0x12, 2, flight_balloon_basket_sprite_frame_bytes_per_row << sh, flight_balloon_basket_sprite_frame_rows,
                           rp++, &count);
                r = next_random_number() & 3;
                if (r == 0) {
                    plane_append_object_record(i, 0x90, 0, 0x14, flight_piano_sprite_frame_bytes_per_row << sh, flight_piano_sprite_frame_rows, rp++, &count);
                } else if (r == 1) {
                    plane_append_object_record(i, 0x90, 0, 0x16, flight_refrigerator_sprite_frame_bytes_per_row << sh, flight_refrigerator_sprite_frame_rows, rp++, &count);
                } else if (r == 2) {
                    plane_append_object_record(i, 0x90, 0, 0x18, flight_anvil_sprite_frame_bytes_per_row << sh, flight_anvil_sprite_frame_rows, rp++, &count);
                } else {
                    plane_append_object_record(i, 0x90, 0, 0x19, flight_ten_ton_weight_sprite_frame_bytes_per_row << sh, flight_ten_ton_weight_sprite_frame_rows, rp++, &count);
                }
                if (plane_course_segment_types[i][0] < 11 && plane_course_segment_types[i][0] != 5 && plane_course_segment_types[i][0] != 6
                    && next_random_number() % 100 > 50 && plane_course_segment_types[i][0] != 7
                    && plane_course_segment_types[i][0] != 8 && f1b == 0 && f20 == 0 && f1e == 0
                    && f1c == 0 && f22 == 0) {
                    f1b = 1;
                    plane_append_object_record(i, 0xb0 - flight_barn_sprite_frame_rows, 0x31, 0, flight_barn_sprite_frame_bytes_per_row << sh, flight_barn_sprite_frame_rows,
                               rp++, &count);
                }
                total += count;
                continue;
            }
            break;
        case 5:
            if (plane_course_segment_types[i][0] < 11 && plane_course_segment_types[i][0] != 5 && plane_course_segment_types[i][0] != 6
                && plane_course_segment_types[i][0] != 7 && plane_course_segment_types[i][0] != 8
                && next_random_number() % 100 < pr9
                && f1b == 0 && f1d == 0 && f20 == 0 && f22 == 0 && f1c == 0 && f1e == 0) {
                if (plane_course_segment_objects[i].index == -1)
                    plane_course_segment_objects[i].index = total;
                f1b = 1;
                plane_append_object_record(i, 0xb0 - flight_barn_sprite_frame_rows, 0x31, 0, flight_barn_sprite_frame_bytes_per_row << sh, flight_barn_sprite_frame_rows,
                           rp++, &count);
                total += count;
                continue;
            }
            break;
        default:
            break;
        }

        f1e = 0;
        f20 = 0;
        f1b = 0;
        f21 = 0;
        f1c = 0;
        f1f = 0;
        f22 = 0;
        f1d = 0;
        total += count;
    }

    if (plane_course_segment_objects[plane_course_segments].index == -1)
        plane_course_segment_objects[plane_course_segments].index = total;
    plane_append_object_record(plane_course_segments, 0xb0 - flight_shed_2_sprite_frame_rows - 8, 0x1b, 0, flight_shed_2_sprite_frame_bytes_per_row << sh, flight_shed_2_sprite_frame_rows,
               rp++, &count);
    plane_append_object_record(plane_course_segments, 0xb0 - flight_wind_sock_sprite_frame_rows - 0x24, 0x3a, 0xffff, flight_wind_sock_sprite_frame_bytes_per_row << sh,
               flight_wind_sock_sprite_frame_rows, rp++, &count);
}
