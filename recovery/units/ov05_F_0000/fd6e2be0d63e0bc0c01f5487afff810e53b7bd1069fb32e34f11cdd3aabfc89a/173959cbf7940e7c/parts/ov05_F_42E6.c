extern unsigned int F_h00_463E();
#define HILL_UNDER_MOUNTAIN 11
#define WATER 12
#define RIGHT_SHORE 13
#define LEFT_SHORE 14
struct Segment {
    int ground;
    int first_object;
};
extern struct Segment G_h01_5E64[130];

/* Fills the next segments with one kind of ground, or with a mixture. Hills are always whole pairs. */
F_h05_42E6(segments, ground, next_segment)
int segments;
char ground;
int *next_segment;
{
    int i;
    unsigned int choice;

    i = *next_segment;
    *next_segment = *next_segment + segments;
    if (i == 0)
        i = 2;
    if (ground == 21) {
        for (; i < *next_segment; i++) {
            if (G_h01_5E64[i - 1].ground != WATER && G_h01_5E64[i - 1].ground != LEFT_SHORE)
                G_h01_5E64[i].ground = LEFT_SHORE;
            else
                G_h01_5E64[i].ground = WATER;
        }
    } else {
        for (; i < *next_segment; i++) {
            if (G_h01_5E64[i - 1].ground == WATER) {
                G_h01_5E64[i].ground = RIGHT_SHORE;
                continue;
            }
            G_h01_5E64[i].ground = 0;
            choice = F_h00_463E() % 100;
            if (G_h01_5E64[i - 1].ground == 1)
                G_h01_5E64[i].ground = 2;
            else if (G_h01_5E64[i - 1].ground == 3)
                G_h01_5E64[i].ground = 4;
            else if (G_h01_5E64[i - 1].ground == 5)
                G_h01_5E64[i].ground = 6;
            else if (G_h01_5E64[i - 1].ground == 7)
                G_h01_5E64[i].ground = HILL_UNDER_MOUNTAIN;
            else if (G_h01_5E64[i - 1].ground == HILL_UNDER_MOUNTAIN)
                G_h01_5E64[i].ground = 8;
            else if (G_h01_5E64[i - 1].ground == 9)
                G_h01_5E64[i].ground = 10;
            else if (ground == 7 && i < *next_segment - 2 && F_h00_463E() % 100 < 95)
                G_h01_5E64[i].ground = 7;
            else if (ground == 3 && i < *next_segment - 2 && F_h00_463E() % 100 < 75)
                G_h01_5E64[i].ground = 3;
            else if (ground == 1 && i < *next_segment - 2 && F_h00_463E() % 100 < 75)
                G_h01_5E64[i].ground = 1;
            else if (choice < 80) {
                if (i < *next_segment - 2 && ground == 20) {
                    choice = F_h00_463E() % 5;
                    switch (choice) {
                    case 0:
                        G_h01_5E64[i].ground = 1;
                        break;
                    case 1:
                        G_h01_5E64[i].ground = 3;
                        break;
                    case 2:
                        G_h01_5E64[i].ground = 5;
                        break;
                    case 3:
                        G_h01_5E64[i].ground = 7;
                        break;
                    case 4:
                        G_h01_5E64[i].ground = 9;
                        break;
                    default:
                        break;
                    }
                }
            }
        }
    }
}
