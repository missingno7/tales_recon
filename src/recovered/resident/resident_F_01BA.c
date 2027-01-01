struct Point { char reserved[36]; unsigned int value; };
struct PointRef { struct Point *point; char reserved[8]; };

extern struct PointRef map_location_table[36];
extern unsigned char visited_adventure_kinds;
extern int request_disk();
extern int show_clue_screen();
extern int LoadSeg();
extern int FreeSeg();
extern int mountain_run();
extern int photo_run();
extern int cave_run();
extern int jg_run();

recovered(arg)
int arg;
{
    int result = 0;
    int unused;

    request_disk(1);
    switch (map_location_table[arg].point->value & 0x000f) {
    case 1:
        LoadSeg(jg_run);
        show_clue_screen(1);
        visited_adventure_kinds |= 1;
        result = jg_run(map_location_table[arg].point->value >> 4);
        FreeSeg(jg_run);
        break;
    case 2:
        LoadSeg(mountain_run);
        show_clue_screen(2);
        visited_adventure_kinds |= 2;
        result = mountain_run(map_location_table[arg].point->value >> 4);
        FreeSeg(mountain_run);
        break;
    case 8:
        LoadSeg(cave_run);
        show_clue_screen(4);
        visited_adventure_kinds |= 4;
        result = cave_run(map_location_table[arg].point->value >> 4);
        FreeSeg(cave_run);
        break;
    case 4:
        LoadSeg(photo_run);
        show_clue_screen(8);
        visited_adventure_kinds |= 8;
        result = photo_run(map_location_table[arg].point->value >> 4);
        FreeSeg(photo_run);
        break;
    default:
        break;
    }
    return result;
}