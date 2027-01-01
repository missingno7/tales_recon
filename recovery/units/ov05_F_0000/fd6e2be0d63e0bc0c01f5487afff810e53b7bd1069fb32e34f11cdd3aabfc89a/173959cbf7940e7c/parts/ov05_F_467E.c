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
extern char G_h01_46E0;
extern unsigned int F_h00_463E();
#define HILL_UNDER_MOUNTAIN 11
#define WATER 12
#define RUNWAY 15
#define BALLOON 17
#define BASKET 18
#define PIANO 20
#define REFRIGERATOR 22
#define ANVIL 24
#define TEN_TON_WEIGHT 25
#define SHED_AT_START 26
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define SAUCER 29
#define BEAM 31
#define ROCKET 32
#define CLOUD 33
#define MOUNTAIN 35
#define STORM_CLOUD 40
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define SMALL_SPOUT 44
#define LARGE_SPOUT 45
#define WHALE 46
#define BARN 49
#define POWER_LINES 52
#define ROCKET_LAUNCHER 56
#define WIND_SOCK 58
struct Segment {
    int ground;
    int first_object;
};
struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};
struct Size {
    int width, height;
};
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern int G_h01_5E42;
extern char G_h01_5E5F;
extern char G_h01_5E61;
extern char G_h01_5E60;
extern char G_h01_5E62;
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_54C8;
extern struct Sprite G_h01_54FE;
extern struct Sprite G_h01_5D40;
extern struct Sprite G_h01_5AEE;
extern struct Sprite G_h01_5534[2];
extern struct Sprite G_h01_57C0[2];
extern struct Sprite G_h01_582C;
extern struct Sprite G_h01_5862;
extern struct Sprite G_h01_55A4;
extern struct Sprite G_h01_55DA;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_5754;
extern struct Sprite G_h01_578A;
extern struct Sprite G_h01_5646;
extern struct Sprite G_h01_5BFC;
extern struct Sprite G_h01_5B24;
extern struct Sprite G_h01_5A4C;
extern struct Sprite G_h01_59E0;
extern struct Sprite G_h01_5A16;
extern struct Sprite G_h01_589C;
extern struct Sprite G_h01_5908;
#define PIXELS(sprite) sprite.frame_bytes_per_row << to_pixels
#define SET_CHANCES(mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn) \
    F_h05_5C08(&mountain_chance, &saucer_chance, &cloud_chance, &storm_chance, &whale_chance, \
                      &lines_chance, &rocket_chance, &tower_chance, &balloon_chance, &barn_chance, \
                      mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn)

/* Puts the objects into the course, by chance and by difficulty; the second half has more of them. Most kinds
 * do not follow one another directly. */
F_h05_467E(segments)
int segments;
{
    unsigned int i;
    unsigned int chance;
    unsigned int picture;
    int total;
    struct FlightObject *object;
    int count;
    unsigned int choice;

    char mountain_chance, saucer_chance, cloud_chance, storm_chance, whale_chance, lines_chance,
        rocket_chance, tower_chance, balloon_chance, barn_chance;
    char had_barn, had_mountain, had_balloon, had_tower, had_whale, had_lines, unused, had_rocket,
        last_cloud_y, had_saucer;
    int to_pixels;

    total = 2;
    mountain_chance = 0;
    saucer_chance = 0;
    cloud_chance = 0;
    storm_chance = 0;
    whale_chance = 0;
    lines_chance = 0;
    rocket_chance = 0;
    tower_chance = 0;
    balloon_chance = 0;
    barn_chance = 0;
    had_barn = 0;
    had_mountain = 0;
    had_balloon = 0;
    had_tower = 0;
    had_whale = 0;
    had_lines = 0;
    unused = 0;
    had_rocket = 0;
    last_cloud_y = 0;
    had_saucer = 0;
    to_pixels = 3;
    object = G_h01_606C;
    G_h01_5E64[0].first_object = 0;
    F_h05_5BBC(0, 176 - G_h01_54C8.frame_rows - 8, SHED_AT_START, 0,
                     PIXELS(G_h01_54C8), G_h01_54C8.frame_rows,
                     object++, &count);
    F_h05_5BBC(0, 176 - G_h01_5D40.frame_rows - 36, WIND_SOCK, 0,
                     PIXELS(G_h01_5D40),
                     G_h01_5D40.frame_rows, object++, &count);
    choice = F_h00_463E();
    choice &= 3;

    for (i = 2; (unsigned int)i <= (unsigned int)(segments - 2) && total < 257; i++) {
        if (G_h01_46E0 == 0 && i == 2) {
            SET_CHANCES(5, 0, 6, 2, 2, 4, 0, 0, 5, 5);
        } else if (G_h01_46E0 == 0 && i == (segments >> 1)) {
            SET_CHANCES(10, 0, 12, 2, 6, 5, 4, 10, 9, 8);
        } else if (G_h01_46E0 == 1 && i == 2) {
            SET_CHANCES(20, 0, 12, 2, 6, 10, 8, 40, 25, 15);
        } else if (G_h01_46E0 == 1 && i == (segments >> 1)) {
            SET_CHANCES(40, 5, 22, 4, 10, 20, 13, 60, 40, 25);
        } else if (G_h01_46E0 == 2 && i == 2) {
            SET_CHANCES(60, 10, 28, 6, 15, 35, 25, 80, 55, 35);
        } else if (G_h01_46E0 == 2 && i == (segments >> 1)) {
            SET_CHANCES(80, 20, 35, 10, 25, 50, 35, 100, 70, 45);
        }

        count = 0;
        choice = F_h00_463E() % 6;

        if (G_h01_5E64[i].ground == HILL_UNDER_MOUNTAIN && G_h01_5E61 != 0 &&
            had_lines == 0 && F_h00_463E() % 100 < mountain_chance) {
            if (G_h01_5E64[i].first_object == -1)
                G_h01_5E64[i].first_object = total;
            had_mountain = 1;
            F_h05_5BBC(i, 160 - G_h01_55A0->height, MOUNTAIN, 0, G_h01_55A0->width << 3,
                             G_h01_55A0->height, object++, &count);
            if (G_h01_5E64[i].ground < 10 && G_h01_5E64[i].ground != 5 &&
                G_h01_5E64[i].ground != 6 && F_h00_463E() % 100 < 40 &&
                (unsigned int)G_h01_55A0->height > 80 && had_barn == 0) {
                had_barn = 1;
                F_h05_5BBC(i, 176 - G_h01_5AEE.frame_rows, BARN, 0,
                                 PIXELS(G_h01_5AEE),
                                 G_h01_5AEE.frame_rows, object++, &count);
            }
            total += count;
            continue;
        }

        if (G_h01_5E64[i].ground == HILL_UNDER_MOUNTAIN) {
            G_h01_5E64[i].ground = 8;
            if (G_h01_5E64[i + 1].ground != RUNWAY)
                G_h01_5E64[i + 1].ground = 0;
        }

        if (F_h00_463E() % 100 < saucer_chance && had_saucer == 0 && had_mountain == 0 &&
            had_tower == 0 && had_barn == 0 && unused == 0 && had_lines == 0 && had_balloon == 0 &&
            had_rocket == 0 && had_whale == 0 && i > 5 &&
            G_h01_5E64[i - 1].ground != HILL_UNDER_MOUNTAIN && G_h01_5E62 != 0) {
            had_saucer = 1;
            if (G_h01_5E64[i].first_object == -1)
                G_h01_5E64[i].first_object = total;
            F_h05_5BBC(i, -10, SAUCER, 0, PIXELS(G_h01_589C),
                             G_h01_589C.frame_rows, object++, &count);
            F_h05_5BBC(i, 0, BEAM, 0, PIXELS(G_h01_5908),
                             G_h01_5908.frame_rows, object++, &count);
            if (G_h01_5E64[i].ground < 11 && G_h01_5E64[i].ground != 5 &&
                G_h01_5E64[i].ground != 6 && G_h01_5E64[i].ground != 7 &&
                G_h01_5E64[i].ground != 8 && F_h00_463E() % 100 < 50 && had_barn == 0) {
                had_barn = 1;
                F_h05_5BBC(i, 176 - G_h01_5AEE.frame_rows, BARN, 0,
                                 PIXELS(G_h01_5AEE),
                                 G_h01_5AEE.frame_rows, object++, &count);
                goto saucer_done;
            }
            if (F_h00_463E() % 100 < 35 && had_lines == 0 && G_h01_5E64[i].ground < 11) {
                had_lines = 1;
                F_h05_5BBC(i, 176 - G_h01_5B24.frame_rows, POWER_LINES, 0,
                                 PIXELS(G_h01_5B24),
                                 G_h01_5B24.frame_rows, object++, &count);
            }
        saucer_done:
            total += count;
            continue;
        }

        chance = F_h00_463E() % 100;
        if (chance <= (unsigned int)cloud_chance) {
            if (G_h01_5E64[i].first_object == -1)
                G_h01_5E64[i].first_object = total;
            picture = (chance & 1) ? 0 : 1;
            if (chance > 18 && chance < 30)
                chance += 25;
            else if (chance > 2 && chance < 10)
                chance -= 16;
            if (last_cloud_y > chance - 10 && last_cloud_y < chance + 10) {
                if (F_h00_463E() & 1)
                    chance += 20;
                else
                    chance -= 20;
            }
            last_cloud_y = (char)chance;
            F_h05_5BBC(i, chance, CLOUD, picture,
                             G_h01_5534[picture].frame_bytes_per_row << to_pixels,
                             G_h01_5534[picture].frame_rows, object++, &count);
        } else if (chance > (unsigned int)cloud_chance &&
                   chance < (unsigned int)cloud_chance + (unsigned int)storm_chance &&
                   G_h01_5E5F != 0) {
            if (G_h01_5E64[i].first_object == -1)
                G_h01_5E64[i].first_object = total;
            chance = F_h00_463E() % 50;
            if (chance > 10 && chance < 40)
                chance -= 20;
            picture = (F_h00_463E() & 1) ? 0 : 1;
            F_h05_5BBC(i, chance, STORM_CLOUD, picture,
                             G_h01_57C0[picture].frame_bytes_per_row << to_pixels,
                             G_h01_57C0[picture].frame_rows, object++, &count);
            F_h05_5BBC(i, G_h01_57C0[picture].frame_rows + chance - 16, SMALL_LIGHTNING,
                             0, PIXELS(G_h01_582C),
                             G_h01_582C.frame_rows, object++, &count);
            F_h05_5BBC(i, G_h01_57C0[picture].frame_rows + chance - 16, LARGE_LIGHTNING,
                             0, PIXELS(G_h01_5862),
                             G_h01_5862.frame_rows, object++, &count);
            if (G_h01_5E64[i].ground < 11 && G_h01_5E64[i].ground != 5 &&
                G_h01_5E64[i].ground != 6 && G_h01_5E64[i].ground != 7 &&
                G_h01_5E64[i].ground != 8 && F_h00_463E() % 100 < 20 && had_lines == 0 &&
                had_mountain == 0 && had_tower == 0 && had_barn == 0) {
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                had_barn = 1;
                F_h05_5BBC(i, 176 - G_h01_5AEE.frame_rows, BARN, 0,
                                 PIXELS(G_h01_5AEE),
                                 G_h01_5AEE.frame_rows, object++, &count);
                goto storm_done;
            }
            if (G_h01_5E64[i].ground < 11 && had_lines == 0 && had_mountain == 0 && had_tower == 0 &&
                had_barn == 0 && F_h00_463E() % 100 < 40) {
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                had_lines = 1;
                F_h05_5BBC(i, 176 - G_h01_5B24.frame_rows, POWER_LINES, 0,
                                 PIXELS(G_h01_5B24),
                                 G_h01_5B24.frame_rows, object++, &count);
            }
        storm_done:
            total += count;
            continue;
        }

        if (G_h01_5E64[i].ground == WATER && F_h00_463E() % 100 < whale_chance &&
            had_whale == 0 && had_balloon == 0) {
            had_whale = 1;
            if (G_h01_5E64[i].first_object == -1)
                G_h01_5E64[i].first_object = total;
            F_h05_5BBC(i, 139, WHALE, 0, PIXELS(G_h01_5A4C),
                             G_h01_5A4C.frame_rows, object++, &count);
            F_h05_5BBC(i, 139 - G_h01_59E0.frame_rows, SMALL_SPOUT, 0,
                             PIXELS(G_h01_59E0),
                             G_h01_59E0.frame_rows, object++, &count);
            F_h05_5BBC(i, 139 - G_h01_5A16.frame_rows, LARGE_SPOUT, 0,
                             PIXELS(G_h01_5A16),
                             G_h01_5A16.frame_rows, object++, &count);
            total += count;
            continue;
        }

        switch (choice) {
        case 0:
            if (G_h01_5E64[i].ground < 11 && F_h00_463E() % 100 < lines_chance &&
                had_lines == 0 && had_mountain == 0 && had_tower == 0 && had_barn == 0) {
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                had_lines = 1;
                F_h05_5BBC(i, 176 - G_h01_5B24.frame_rows, POWER_LINES, 0,
                                 PIXELS(G_h01_5B24),
                                 G_h01_5B24.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        case 1:
        case 2:
            if (G_h01_5E64[i].ground < 12 && F_h00_463E() % 100 < rocket_chance &&
                had_rocket == 0 && had_barn == 0) {
                had_rocket = 1;
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                F_h05_5BBC(i, 160 - G_h01_5BFC.frame_rows + 4, ROCKET_LAUNCHER, 2,
                                 PIXELS(G_h01_5BFC),
                                 G_h01_5BFC.frame_rows, object++, &count);
                F_h05_5BBC(i, 160 - G_h01_5646.frame_rows + 4, ROCKET, 0,
                                 PIXELS(G_h01_5646),
                                 G_h01_5646.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        case 3:
            if (G_h01_5E64[i].ground == 0 && G_h01_5E60 != 0 &&
                F_h00_463E() % 100 < tower_chance && had_tower == 0 && had_mountain == 0 &&
                had_lines == 0 && had_barn == 0 && had_balloon == 0) {
                had_tower = 1;
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                F_h05_5BBC(i, 160 - G_h01_5898->height + 1, RADIO_TOWER, 0,
                                 G_h01_5898->width << 3, G_h01_5898->height, object++,
                                 &count);
                total += count;
                continue;
            }
            break;
        case 4:
            if (F_h00_463E() % 100 < balloon_chance && had_balloon == 0 && had_tower == 0 &&
                had_mountain == 0) {
                had_balloon = 1;
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                if (F_h00_463E() & 1)
                    chance = 0;
                F_h05_5BBC(i, chance, BALLOON, 0,
                                 PIXELS(G_h01_55A4),
                                 G_h01_55A4.frame_rows, object++, &count);
                F_h05_5BBC(i, chance + G_h01_55A4.frame_rows, BASKET, 2,
                                 PIXELS(G_h01_55DA),
                                 G_h01_55DA.frame_rows, object++, &count);
                chance = F_h00_463E() & 3;
                if (chance == 0) {
                    F_h05_5BBC(i, 144, 0, PIANO, PIXELS(G_h01_567C),
                                     G_h01_567C.frame_rows, object++, &count);
                } else if (chance == 1) {
                    F_h05_5BBC(i, 144, 0, REFRIGERATOR,
                                     PIXELS(G_h01_56E8),
                                     G_h01_56E8.frame_rows, object++, &count);
                } else if (chance == 2) {
                    F_h05_5BBC(i, 144, 0, ANVIL, PIXELS(G_h01_5754),
                                     G_h01_5754.frame_rows, object++, &count);
                } else {
                    F_h05_5BBC(i, 144, 0, TEN_TON_WEIGHT,
                                     PIXELS(G_h01_578A),
                                     G_h01_578A.frame_rows, object++, &count);
                }
                if (G_h01_5E64[i].ground < 11 && G_h01_5E64[i].ground != 5 &&
                    G_h01_5E64[i].ground != 6 && F_h00_463E() % 100 > 50 &&
                    G_h01_5E64[i].ground != 7 && G_h01_5E64[i].ground != 8 && had_barn == 0 &&
                    had_lines == 0 && had_tower == 0 && had_mountain == 0 && had_rocket == 0) {
                    had_barn = 1;
                    F_h05_5BBC(i, 176 - G_h01_5AEE.frame_rows, BARN, 0,
                                     PIXELS(G_h01_5AEE),
                                     G_h01_5AEE.frame_rows, object++, &count);
                }
                total += count;
                continue;
            }
            break;
        case 5:
            if (G_h01_5E64[i].ground < 11 && G_h01_5E64[i].ground != 5 &&
                G_h01_5E64[i].ground != 6 && G_h01_5E64[i].ground != 7 &&
                G_h01_5E64[i].ground != 8 && F_h00_463E() % 100 < barn_chance && had_barn == 0 &&
                had_balloon == 0 && had_lines == 0 && had_rocket == 0 && had_mountain == 0 &&
                had_tower == 0) {
                if (G_h01_5E64[i].first_object == -1)
                    G_h01_5E64[i].first_object = total;
                had_barn = 1;
                F_h05_5BBC(i, 176 - G_h01_5AEE.frame_rows, BARN, 0,
                                 PIXELS(G_h01_5AEE),
                                 G_h01_5AEE.frame_rows, object++, &count);
                total += count;
                continue;
            }
            break;
        default:
            break;
        }

        had_tower = 0;
        had_lines = 0;
        had_barn = 0;
        unused = 0;
        had_mountain = 0;
        had_whale = 0;
        had_rocket = 0;
        had_balloon = 0;
        total += count;
    }

    if (G_h01_5E64[G_h01_5E42].first_object == -1)
        G_h01_5E64[G_h01_5E42].first_object = total;
    F_h05_5BBC(G_h01_5E42, 176 - G_h01_54FE.frame_rows - 8, SHED_AT_END, 0,
                     PIXELS(G_h01_54FE), G_h01_54FE.frame_rows,
                     object++, &count);
    F_h05_5BBC(G_h01_5E42, 176 - G_h01_5D40.frame_rows - 36, WIND_SOCK, -1,
                     PIXELS(G_h01_5D40),
                     G_h01_5D40.frame_rows, object++, &count);
}
