#define FIRE 0x80
#define SCENE_CHANGE_SOUND 33
#define BUTTON_SOUND 36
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
extern char G_h01_46E0;
extern char G_h01_46E1;
extern char G_h01_46E2;
extern long G_h01_46F2;
extern long G_h01_46EA;
extern struct MapPlace G_h01_4524[35];
extern long G_h01_46CA;
extern char *G_h01_46D6;
extern long G_h01_2A16;
extern int F_h00_0640();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_35DC();
extern unsigned int F_h00_463E();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_86A8();
extern int F_h00_8BC8();
extern int F_h00_8044();
extern char G_h01_1424;
extern char G_h01_3AB2;
extern unsigned char G_h01_46C8;
extern char G_h01_17A6[1];
extern long F_h03_154E();
extern char F_h14_0412();
extern char F_h14_04A8();
extern char F_h14_0540();
extern int F_h14_03C2();

/* One treasure of the rival, when his last journey is over. In the easy game he takes the next free one, in
 * the others he chooses by distance and value; with enough money he goes home. is_meeting is set when he won
 * a race against the player's plane: then he always gets the treasure. */
recovered(is_meeting)
char is_meeting;
{
    unsigned int chance;
    int unused_1;
    int unused_2;
    int unused_3;
    int unused_4;
    int unused_5;
    int unused_6;
    int half_width;
    int key;

    if (G_h01_46E2 > G_h01_46E1 || G_h01_46E1 <= 1 || G_h01_46C8 == 0) {
        if (is_meeting == 0)
            return;
    }

    F_h00_8BC8(G_h01_46CA, 0L);

    if (is_meeting == 0) {
        switch ((long)G_h01_46E0) {
        case 0:
            if (G_h01_46EA > 1000L)
                G_h01_3AB2 = 0;
            else
                G_h01_3AB2 = F_h14_03C2(G_h01_1424);
            break;
        case 1:
            if (G_h01_46EA > 5000L) {
                G_h01_3AB2 = 0;
            } else if (G_h01_46E2 & 1) {
                G_h01_3AB2 = F_h14_04A8(G_h01_1424);
            } else {
                G_h01_3AB2 = F_h14_0412(G_h01_1424);
            }
            break;
        case 2:
            if (G_h01_46EA > 10000L)
                G_h01_3AB2 = 0;
            else
                G_h01_3AB2 = F_h14_0540(G_h01_1424);
            break;
        }
    }

    G_h01_46E2 += F_h03_154E(G_h01_1424, G_h01_3AB2);
    if (G_h01_3AB2 != 0) {
        chance = F_h00_463E() % 100;
        if (chance < 25)
            --G_h01_46E2;
        else if (chance < 50)
            ++G_h01_46E2;
        else if (chance < 55 && is_meeting == 0)
            G_h01_46EA = 0L;

        chance = F_h00_463E();
        if ((chance & 1) || is_meeting) {
            G_h01_4524[(long)G_h01_3AB2].rival_has_treasure = 1;
            G_h01_46EA +=
                G_h01_4524[(long)G_h01_3AB2].treasure->value;
            F_h00_0640(10);

            chance = F_h00_463E();
            if (chance & 1) {
                F_h00_35DC(168, 60, "Give it up,", 1, 0);
                F_h00_35DC(168, 76, "Scrooge!", 1, 0);
            } else {
                F_h00_35DC(168, 60, "You don't have a", 1, 0);
                F_h00_35DC(168, 76, "chance, McDuck!", 1, 0);
            }
            F_h00_35DC(168, 100, "I've taken the", 1, 0);
            F_h00_35DC(168, 116, "treasure from", 1, 0);

            half_width = F_h00_8044(G_h01_4524[(long)G_h01_3AB2].location->name);
            half_width <<= 2;
            F_h00_35DC(224 - half_width, 132,
                      G_h01_4524[(long)G_h01_3AB2].location->name, 1, 0);
            F_h00_35DC(224 + half_width, 132, ".", 1, 0);
            F_h00_57D2(110);
            F_h00_307C();
            G_h01_46D6 = G_h01_17A6;
            F_h00_31AA(G_h01_17A6);
            F_h00_435E();

            key = 0;
            while (G_h01_2A16 != 0L) {
                key = F_h00_4376();
                if (key & FIRE)
                    break;
                F_h00_86A8(10L);
                key = 1;
            }
            if (key == 0 && F_h00_134C(40))
                F_h00_57D2(BUTTON_SOUND);
            F_h00_330E();
            F_h00_57D2(SCENE_CHANGE_SOUND);
        }
    } else {
        G_h01_46F2 += G_h01_46EA;
        G_h01_46EA = 0L;
    }
    G_h01_1424 = G_h01_3AB2;
}

#define LOCATIONS 35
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

F_h14_03C2(here)
char here;
{
    int i;

    for (i = 1; i < LOCATIONS; ++i) {
        if (i == here || G_h01_4524[i].player_has_treasure || G_h01_4524[i].rival_has_treasure)
            continue;
        break;
    }
    return i;
}

struct FlagEntry { char value; char pad[11]; };
struct LinkEntry { char *target; char pad[8]; };
extern struct LinkEntry G_h01_4528[35];
extern struct FlagEntry G_h01_452E[35];
extern struct FlagEntry G_h01_452F[35];

char
F_h14_0412(excluded)
char excluded;
{
    char i;
    char winner;
    int best;
    int value;

    best = 0;
    winner = 35;
    for (i = 1; i < 35; i++) {
        if (i != excluded && !G_h01_452E[i].value && !G_h01_452F[i].value) {
            value = ((int *)G_h01_4528[i].target)[1];
            if (value > best) {
                best = value;
                winner = i;
            }
        }
    }
    return winner;
}

struct FlagEntry { char value; char pad[11]; };
extern struct FlagEntry G_h01_452E[35];
extern struct FlagEntry G_h01_452F[35];
extern char F_h03_154E();

char
F_h14_04A8(excluded)
char excluded;
{
    char i;
    char winner;
    int best;
    int cost;

    winner = 35;
    best = 16000;
    for (i = 1; i < 35; i++) {
        if (i != excluded && !G_h01_452E[i].value && !G_h01_452F[i].value) {
            cost = F_h03_154E(excluded, i);
            if (cost < best) {
                best = cost;
                winner = i;
            }
        }
    }
    return winner;
}

struct FlagEntry { char value; char pad[11]; };
struct LinkEntry { char *target; char pad[8]; };
extern struct LinkEntry G_h01_4528[35];
extern struct FlagEntry G_h01_452E[35];
extern struct FlagEntry G_h01_452F[35];
extern char F_h03_154E();

char
F_h14_0540(excluded)
char excluded;
{
    char i;
    char winner;
    int best;
    int ratio;
    int cost;
    int value;

    winner = 35;
    best = 0;
    for (i = 1; i < 35; i++) {
        if (i != excluded && !G_h01_452E[i].value && !G_h01_452F[i].value) {
            cost = F_h03_154E(excluded, i);
            value = ((int *)G_h01_4528[i].target)[1];
            ratio = value / cost;
            if (ratio > best) {
                best = ratio;
                winner = i;
            }
        }
    }
    return winner;
}

