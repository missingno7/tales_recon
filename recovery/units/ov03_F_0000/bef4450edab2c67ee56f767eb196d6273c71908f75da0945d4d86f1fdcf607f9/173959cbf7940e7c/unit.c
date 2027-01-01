extern int F_h04_1E36();
extern int F_h04_27FE();

recovered()
{
    F_h04_1E36();
    F_h03_001C();
    F_h04_27FE("");
}

#define FIRE 0x80
#define LOCATIONS 35
#define OFFICE 35
#define MONEY_BIN 38
#define INVESTMENTS 39
#define CONTROL_CENTER 40
#define NO_SOUND 0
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
#define WAIT_FOR_SOUND() while (G_h01_2A16 != 0)
extern char G_h01_46E0;
extern char G_h01_46E1;
extern char G_h01_46E2;
extern char G_h01_46E3;
extern char G_h01_46E4;
extern char G_h01_46E5;
extern char G_h01_4705;
extern long G_h01_46E6;
extern long G_h01_4706;
extern long G_h01_46EE;
extern long G_h01_46F2;
extern long G_h01_46EA;
extern int G_h01_46FE;
extern struct MapPlace G_h01_4524[35];
extern char *G_h01_46D6;
extern long G_h01_2C26;
extern char G_h01_2C2C;
extern char G_h01_1766[1];
extern long G_h01_46DA;
extern long G_h01_4700;
extern long G_h01_2A16;
extern char G_h01_4704;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern int F_h00_0640();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_35DC();
extern int F_h00_09C0();
extern unsigned int F_h00_463E();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern long F_h00_86DC();
extern int F_h00_7522();
extern int F_h00_8044();
#define LAST_DAY 30
#define MAP_WITH_PLANE 36
#define TIME_IS_OVER 37
#define NO_TURN -5
extern int G_h01_46F6;
extern char G_h01_46DF;
extern unsigned char G_h01_46C8;
extern char G_h01_1866[1];
extern char G_h01_17A6[1];
extern char G_h01_17E6[1];
extern char G_h01_18A6[1];
extern int F_h00_8AD2();
extern int F_h04_1302();
extern int F_h04_149C();
extern int F_h04_0536();
extern int F_h04_0000();
extern int F_h13_02BE();
extern int F_h15_0000();
extern int F_h12_0000();
extern int F_h07_0000();
extern int F_h05_0000();
extern int F_h00_01BA();
extern int F_h14_03AE();
extern int F_h14_0000();
extern int F_h07_1A02();
extern int F_h04_1A3A();
extern int F_h04_1AA2();
extern int F_h04_1B94();
extern int F_h04_1D32();
long F_h03_154E();
#define SHOW_MESSAGE(palette, polls) \
    F_h00_307C(); \
    G_h01_46D6 = palette; \
    F_h00_31AA(palette); \
    if (F_h00_134C(polls)) \
        F_h00_57D2(BUTTON_SOUND)

/* Contest after contest until the player has enough. A contest is a loop over places: the numbers above the
 * locations of the map are rooms of the office. F_h00_7522 gives the memory of an overlay back. */
F_h03_001C()
{
    char place;
    int has_enough;
    int contest_is_over;
    int days;
    int i;
    int choice;
    int result;
    unsigned int chance;
    char security_must_ask[13];
    char last_map;
    char rival_flies;

    result = 0;
    F_h00_0FDE(1);
    G_h01_46DA = F_h00_86DC("DT1:main.arc", 1005L);
    G_h01_46F6++;
    F_h00_2816(G_h01_46DA);
    G_h01_4700 = G_h01_46DA;
    i = 0;
    do {
        F_h00_8AD2((long)i);
        i++;
    } while (i < 8);
    F_h04_1302();
    G_h01_4704 = 0;
    F_h00_4EC6();
    F_h00_7522(F_h04_1302);
    F_h04_149C();
    has_enough = 0;
    while (!has_enough) {

        G_h01_4705 = 0;
        G_h01_46E4 = 0;
        G_h01_46E5 = 0;
        G_h01_46C8 = 0;
        G_h01_46E1 = 1;
        G_h01_46DF = 0;
        G_h01_46E6 = 0;
        G_h01_46EE = 0;
        G_h01_46EA = 0;
        G_h01_46F2 = 0;
        G_h01_46E2 = 1;
        F_h04_0536();
        F_h04_0000();
        F_h00_7522(F_h04_1302);
        G_h01_46E3 = OFFICE;
        place = OFFICE;
        security_must_ask[0] = 1;
        i = 0;
        do {
            F_h00_8AD2((long)i);
            i++;
        } while (i < 8);
        G_h01_46FE = 0;
        contest_is_over = 0;
        while (contest_is_over == 0) {
            switch (place) {
            case OFFICE:
                G_h01_46E1 += F_h03_154E(G_h01_46E3, place);
                G_h01_46E3 = OFFICE;
                if (G_h01_46E1 <= LAST_DAY) {
                    place = F_h13_02BE();
                    F_h00_7522(F_h13_02BE);
                } else {
                    place = 0;
                }
                break;

            case 0:
                G_h01_46FE = 0;
                G_h01_46E1 += F_h03_154E(G_h01_46E3, place);
                G_h01_46E3 = 0;
                F_h03_1500();
                if (G_h01_46E1 >= LAST_DAY)
                    contest_is_over = 1;
                else
                    place = MAP_WITH_PLANE;
                break;

            case TIME_IS_OVER:
                G_h01_46E3 = TIME_IS_OVER;
                G_h01_46E1 = LAST_DAY;
                place = 0;
                break;

            case MAP_WITH_PLANE:
                place = F_h15_0000(0, security_must_ask);
                last_map = MAP_WITH_PLANE;
                F_h00_7522(F_h15_0000);
                result = NO_TURN;
                break;

            case CONTROL_CENTER:
                place = F_h15_0000(1, security_must_ask);
                last_map = CONTROL_CENTER;
                F_h00_7522(F_h15_0000);
                break;

            case MONEY_BIN:
                result = F_h12_0000();
                F_h00_0640(9);
                if (result != 0) {
                    F_h00_35DC(176, 60, "It must be", 1, 0);
                    F_h00_35DC(176, 76, "your lucky day!", 1, 0);
                    F_h00_35DC(176, 92, "That rare coin", 1, 0);
                    F_h00_35DC(176, 108, "is worth $1000!", 1, 0);
                    G_h01_46E6 += 1000;
                } else {
                    F_h00_35DC(184, 60, "Mr. McDuck,", 1, 0);
                    F_h00_35DC(184, 76, "don't forget", 1, 0);
                    F_h00_35DC(184, 92, "about the", 1, 0);
                    F_h00_35DC(184, 108, "contest!", 1, 0);
                }
                SHOW_MESSAGE(G_h01_1766, 50);
                F_h00_330E();
                F_h00_7522(F_h12_0000);
                place = OFFICE;
                break;

            case INVESTMENTS:
                F_h07_0000();
                F_h00_7522(F_h07_0000);
                place = OFFICE;
                break;

            default:
                G_h01_46FE = 0;
                if (G_h01_4524[place].player_has_treasure != 0) {
                    F_h00_0640(3);
                    F_h00_35DC(168, 60, "Uh...", 1, 0);
                    F_h00_35DC(168, 76, "Gee, Mr. McD,", 1, 0);
                    F_h00_35DC(168, 92, "you already have", 1, 0);
                    F_h00_35DC(168, 108, "that treasure.", 1, 0);
                    F_h00_35DC(168, 132, "Why don't I", 1, 0);
                    F_h00_35DC(168, 148, "take you to", 1, 0);
                    F_h00_35DC(168, 164, "somewhere else?", 1, 0);
                    SHOW_MESSAGE(G_h01_1866, 80);
                    F_h00_330E();
                    place = last_map;
                    break;
                }
                if (G_h01_4524[place].rival_has_treasure != 0) {
                    F_h00_0640(10);
                    F_h00_35DC(168, 60, "Hah! You're too", 1, 0);
                    F_h00_35DC(168, 76, " late Scrooge!", 1, 0);
                    F_h00_35DC(168, 100, " This treasure", 1, 0);
                    F_h00_35DC(168, 116, "   is mine!", 1, 0);
                    F_h00_57D2(110);
                    F_h00_307C();
                    G_h01_46D6 = G_h01_17A6;
                    F_h00_31AA(G_h01_17A6);
                    F_h00_435E();
                    i = 0;
                    while (G_h01_2A16 != 0) {
                        i = F_h00_4376();
                        if (i & FIRE)
                            break;
                        F_h00_86A8(5L);
                        i = 1;
                    }
                    if (i == 0) {
                        if (F_h00_134C(40))
                            F_h00_57D2(BUTTON_SOUND);
                    }
                    F_h00_330E();
                    F_h00_57D2(SCENE_CHANGE_SOUND);
                    WAIT_FOR_SOUND();
                    F_h00_57D2(NO_SOUND);
                    place = last_map;
                    break;
                }
                i = (char)F_h03_154E(G_h01_46E3, place);
                if (i != 0) {
                    if (G_h01_46E5 != 0) {
                        chance = F_h00_463E() % 100;
                        if ((unsigned int)chance > (unsigned int)((G_h01_46E0 + 1) << 3)) {
                            G_h01_46E1 += F_h03_154E(G_h01_46E3, place);
                            F_h00_57D2(NO_SOUND);
                            F_h00_86A8(5L);
                            F_h00_57D2(84);
                        } else {
                            F_h00_57D2(NO_SOUND);
                            F_h00_86A8(5L);
                            F_h00_57D2(69);
                            WAIT_FOR_SOUND();
                            i = 1;
                            do {
                                if (G_h01_4524[i].player_has_treasure == 0 &&
                                    G_h01_4524[i].rival_has_treasure == 0) {
                                    place = i;
                                    break;
                                }
                                i++;
                            } while (i < LOCATIONS);
                            F_h00_0640(2);
                            F_h00_35DC(168, 60, "The Atomic Matter", 1, 0);
                            F_h00_35DC(168, 76, "Transmitter ", 1, 0);
                            F_h00_35DC(168, 92, "malfunctioned", 1, 0);
                            F_h00_35DC(168, 108, "and sent you to", 1, 0);
                            i = F_h00_8044(G_h01_4524[place].location->name);
                            i = i << 2;
                            F_h00_35DC(232 - i, 124, G_h01_4524[place].location->name, 1, 0);
                            F_h00_35DC(i + 232, 124, ".", 1, 0);
                            SHOW_MESSAGE(G_h01_17E6, 60);
                            F_h00_330E();
                            G_h01_46E1 += F_h03_154E(G_h01_46E3, place);
                        }
                    } else {
                        days = (char)F_h03_154E(G_h01_46E3, place);
                        F_h00_0640(3);
                        F_h00_57D2(SCENE_CHANGE_SOUND);
                        WAIT_FOR_SOUND();
                        F_h00_57D2(NO_SOUND);
                        F_h00_4EC6();
                        F_h00_0FDE(1);
                        i = F_h00_463E() % 3;
                        switch (i) {
                        case 0:
                            F_h00_4D04(3);
                            F_h00_35DC(168, 60, "Launchpad McQuack,", 1, 0);
                            F_h00_35DC(168, 76, "Flying Ace...", 1, 0);
                            F_h00_35DC(168, 92, "At your service!", 1, 0);
                            break;
                        case 1:
                            F_h00_4D04(13);
                            F_h00_35DC(168, 60, "Ready to", 1, 0);
                            F_h00_35DC(168, 76, "hit the skies,", 1, 0);
                            F_h00_35DC(168, 92, "Mr. McD!", 1, 0);
                            break;
                        case 2:
                            F_h00_4D04(14);
                            F_h00_35DC(168, 60, "Ready to", 1, 0);
                            F_h00_35DC(168, 76, "take off,", 1, 0);
                            F_h00_35DC(168, 92, "Mr. McD!", 1, 0);
                            break;
                        }

                        F_h00_0FDE(1);
                        F_h00_2816(G_h01_46DA);
                        F_h00_307C();
                        G_h01_46D6 = G_h01_1866;
                        F_h00_31AA(G_h01_1866);
                        F_h00_57D2(119);
                        WAIT_FOR_SOUND();
                        F_h00_4EC6();
                        switch (G_h01_46E0) {
                        case 0:
                            i = 25;
                            break;
                        case 1:
                            i = 50;
                            break;
                        case 2:
                            i = 75;
                            break;
                        }
                        chance = F_h00_463E() % 100;
                        rival_flies = 0;
                        if ((unsigned int)chance < (unsigned int)i) {
                            if (G_h01_4524[place].rival_has_treasure == 0) {
                                rival_flies = 1;
                                F_h14_03AE(G_h01_46E3, place);
                            }
                        }

                        F_h00_7522(F_h04_1302);
                        F_h00_7522(F_h13_02BE);
                        result = F_h05_0000(days, rival_flies);
                        F_h00_7522(F_h05_0000);
                        F_h00_330E();
                        if (result == 0 && rival_flies == 0) {
                            F_h00_0640(2);
                            F_h00_35DC(168, 60, "Sorry, Mr. McDuck,", 1, 0);
                            F_h00_35DC(168, 76, "but it will take", 1, 0);
                            F_h00_35DC(168, 92, "2 days to fix", 1, 0);
                            F_h00_35DC(168, 108, "the plane.", 1, 0);
                            G_h01_46E1 += 2;
                            SHOW_MESSAGE(G_h01_17E6, 60);
                            F_h00_330E();
                            if (G_h01_46E6 > 0) {
                                chance = F_h00_463E();
                                chance = chance % 10;
                                switch (chance) {
                                case 0:
                                case 1:
                                    chance = 0;
                                    break;
                                case 2:
                                case 3:
                                case 4:
                                    chance = G_h01_46E6 >> 3;
                                    break;
                                case 5:
                                case 6:
                                case 7:
                                    chance = G_h01_46E6 >> 2;
                                    break;
                                case 8:
                                case 9:
                                    chance = G_h01_46E6 >> 1;
                                    break;
                                }
                                F_h00_0640(9);
                                F_h00_35DC(168, 44, "I've searched the", 1, 0);
                                F_h00_35DC(168, 60, "wreckage for your", 1, 0);
                                F_h00_35DC(168, 76, "treasure, and I'm", 1, 0);
                                if (chance == 0) {
                                    F_h00_35DC(168, 92, "happy to report", 1, 0);
                                    F_h00_35DC(168, 108, "that nothing", 1, 0);
                                } else {
                                    F_h00_35DC(168, 92, "sorry to report", 1, 0);
                                    F_h00_35DC(168, 108, "that $", 1, 0);
                                    F_h00_09C0(216, 108, (long)chance, 1, 0, 0);
                                    G_h01_46E6 -= chance;
                                }
                                F_h00_35DC(168, 124, "was lost in", 1, 0);
                                F_h00_35DC(168, 140, "the crash!", 1, 0);
                                SHOW_MESSAGE(G_h01_1766, 100);
                                F_h00_330E();
                            }
                        } else if (rival_flies != 0 && result == 0) {
                            F_h14_0000(1);
                            F_h00_7522(F_h14_0000);
                            G_h01_46E3 = place;
                            place = MAP_WITH_PLANE;
                            result = NO_TURN;
                            break;
                        }
                    }
                }
                G_h01_46E3 = place;
                if (G_h01_46E1 > LAST_DAY)
                    break;
                result = F_h00_01BA(G_h01_46E3);
                G_h01_46E1 += 1;
                if (result != 0) {
                    if (G_h01_4706 != 0) {
                        G_h01_4706 = 0;
                        F_h00_0FDE(1);
                        F_h00_2816(G_h01_46DA);
                    } else {
                        F_h00_4EC6();
                        choice = F_h00_463E() % 3;
                        F_h00_0FDE(2);
                        switch (choice) {
                        case 0:
                            F_h00_4D04(11);
                            choice = 119;
                            break;
                        case 1:
                            F_h00_4D04(11);
                            choice = 39;
                            break;
                        case 2:
                            F_h00_4D04(24);
                            choice = 73;
                            break;
                        }
                        G_h01_46DA = G_h01_4700;
                        F_h00_0640(6);
                        F_h00_35DC(168, 60, "Congratulations!", 1, 0);
                        F_h00_35DC(168, 76, "You have acquired", 1, 0);
                        F_h00_35DC(168, 92, "another valuable", 1, 0);
                        F_h00_35DC(168, 108, "   treasure!", 1, 0);
                        i = G_h01_4524[G_h01_46E3].treasure->value;
                        G_h01_46E6 += i;
                        F_h00_35DC(208, 128, "$", 1, 0);
                        F_h00_09C0(216, 128, (long)i, 1, 0, 0);
                        F_h00_330E();
                        F_h00_307C();
                        G_h01_46D6 = G_h01_18A6;
                        F_h00_31AA(G_h01_18A6);
                        F_h00_57D2(choice);
                        G_h01_2C26 = 1;
                        G_h01_2C2C = 8;
                        if (F_h00_134C(40))
                            F_h00_57D2(BUTTON_SOUND);
                        G_h01_2C2C = 0;
                        G_h01_2C26 = 0;
                        F_h00_4EC6();
                    }
                    F_h00_330E();
                    G_h01_4524[G_h01_46E3].player_has_treasure = 1;
                    if (G_h01_46E3 == G_h01_4705) {
                        G_h01_46E4 = 1;
                        F_h00_0640(2);
                        F_h00_35DC(160, 16, "Now that you", 1, 0);
                        F_h00_35DC(160, 32, "have found", 1, 0);
                        F_h00_35DC(160, 48, "bombastium I", 1, 0);
                        F_h00_35DC(160, 64, "can build you", 1, 0);
                        F_h00_35DC(160, 80, "a matter transmitter", 1, 0);
                        F_h00_35DC(160, 96, "you can use", 1, 0);
                        F_h00_35DC(160, 112, "next time you're", 1, 0);
                        F_h00_35DC(160, 128, "in the office", 1, 0);
                        F_h00_35DC(160, 146, "to transport", 1, 0);
                        F_h00_35DC(160, 162, "yourself to any", 1, 0);
                        F_h00_35DC(160, 180, "destination.", 1, 0);
                        F_h00_330E();
                        F_h00_307C();
                        G_h01_46D6 = G_h01_17E6;
                        F_h00_31AA(G_h01_17E6);
                        F_h00_57D2(84);
                        if (F_h00_134C(100))
                            F_h00_57D2(BUTTON_SOUND);
                        F_h00_330E();
                    }
                } else {
                    F_h00_0FDE(1);
                    G_h01_46DA = G_h01_4700;
                    F_h00_2816(G_h01_46DA);
                }
                place = MAP_WITH_PLANE;
                break;
            }
            if (G_h01_46E1 > LAST_DAY) {
                place = 0;
                G_h01_46E3 = 0;
            } else if (result != NO_TURN) {
                F_h14_0000(0);
                F_h00_7522(F_h14_0000);
                F_h07_1A02();
                F_h00_7522(F_h07_1A02);
            }
        }

        if (G_h01_46F2 > G_h01_46EE) {
            F_h04_1A3A(0);
            F_h04_1AA2(0);
        } else {
            F_h04_1A3A(1);
            F_h04_1AA2(1);
        }
        F_h00_4EC6();
        F_h00_0FDE(1);
        F_h00_4D04(0);
        F_h00_0FDE(1);
        F_h00_2816(G_h01_46DA);
        has_enough = F_h04_1B94();
        if (has_enough == 0) {
            F_h04_149C();
        }
        F_h00_57D2(NO_SOUND);
    }
    F_h04_1D32();
    G_h01_46F6--;
}

extern char G_h01_46E1;
extern long G_h01_46E6;
extern long G_h01_46EE;
extern long G_h01_46F2;
extern long G_h01_46EA;
extern long G_h01_46CA;
extern int F_h00_307C();
extern int F_h00_8BC8();
extern int F_h00_7522();
#define LAST_DAY 30
extern int F_h06_0000();

/* Home at the money bin: only money that has arrived there counts at the end. */
F_h03_1500()
{
    F_h00_8BC8(G_h01_46CA, 0L);
    G_h01_46EE += G_h01_46E6;
    if (G_h01_46E1 >= LAST_DAY)
        G_h01_46F2 += G_h01_46EA;
    F_h06_0000();
    F_h00_7522(F_h06_0000);
    G_h01_46E6 = 0L;
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h00_307C();
}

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

