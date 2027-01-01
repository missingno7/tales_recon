#define OFFICE 35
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
struct MapPlace {
    struct Location *location;
    struct Treasure *treasure;
    int purpose_unknown;
    char player_has_treasure, rival_has_treasure;
};
extern struct MapPlace G_h01_4524[35];
extern long F_h00_08FC();

/* One to three days, by the shortest way on a map that goes on at its edges: 272 pixels around the world
 * and 140 from top to bottom. */
long F_h03_154E(from, to)
int from, to;
{
    long distance, other_distance;
    int x1, x2, y1, y2, unused0, unused1;

    if (from == to)
        return 0L;
    if (from == OFFICE) {
        x1 = 56;
        y1 = 64;
    } else {
        x1 = G_h01_4524[from].location->map_x;
        y1 = G_h01_4524[from].location->map_y;
    }
    if (to == OFFICE) {
        x2 = 56;
        y2 = 64;
    } else {
        x2 = G_h01_4524[to].location->map_x;
        y2 = G_h01_4524[to].location->map_y;
    }

    distance = F_h00_08FC(x1, x2, y1, y2);
    if (x1 < x2)
        other_distance = F_h00_08FC(x1 + 272, x2, y1, y2);
    else
        other_distance = F_h00_08FC(x1, x2 + 272, y1, y2);
    if (other_distance < distance)
        distance = other_distance;

    if (y1 < y2)
        other_distance = F_h00_08FC(x1, x2, y1 + 140, y2);
    else
        other_distance = F_h00_08FC(x1, x2, y1, y2 + 140);
    if (other_distance < distance)
        distance = other_distance;

    if (x1 < x2)
        x1 += 272;
    else
        x2 += 272;
    if (y1 < y2)
        y1 += 140;
    else
        y2 += 140;
    other_distance = F_h00_08FC(x1, x2, y1, y2);
    if (other_distance < distance)
        distance = other_distance;

    distance = distance / 6606L + 1L;
    if (distance > 3L)
        distance = 3L;
    return distance;
}
