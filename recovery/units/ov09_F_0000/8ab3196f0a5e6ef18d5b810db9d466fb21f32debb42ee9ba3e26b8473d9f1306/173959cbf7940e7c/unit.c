#define DIRECTION 0x3f
#define UP 1
#define UP_RIGHT 2
#define RIGHT 3
#define LEFT 7
#define UP_LEFT 8
#define FIRE 0x80
#define NO_SOUND 0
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
struct MapPlace {
    struct Location *location;
    struct Treasure *treasure;
    int purpose_unknown;
    char player_has_treasure, rival_has_treasure;
};
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern char G_h01_46E0;
extern char G_h01_46E1;
extern char G_h01_46E3;
extern long G_h01_46E6;
extern long G_h01_4706;
extern struct MapPlace G_h01_4524[35];
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_46D6;
extern long G_h01_2C26;
extern char G_h01_2C2C;
extern char G_h01_5E5E;
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_307C();
extern int F_h00_30F0();
extern int F_h00_3178();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern int F_h00_09C0();
extern unsigned int F_h00_463E();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern long F_h00_86DC();
extern int F_h00_868C();
#define GORILLA 14
#define BEAR 15
#define MONKEY 16
#define ELEPHANT_1 17
#define ELEPHANT_2 18
#define LLAMA 19
#define LYNX_1 20
#define LYNX_2 21
#define RHINOCEROS_1 22
#define RHINOCEROS_2 23
#define TIGER_1 24
#define TIGER_2 25
#define ZEBRA_1 26
#define ZEBRA_2 27
#define MOOSE_1 28
#define MOOSE_2 29
#define RARE(animal) (animal + 16)
#define ANIMALS 32
#define FILM 12
#define PICTURE_HEIGHT 176L
#define AIM_LEFT 0
#define AIM_AHEAD 1
#define AIM_RIGHT 2
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};
struct AnimalFacts {
    char places;
    char unused;
    int anchor_x, anchor_y;
};
struct Point {
    int x, y;
};
extern unsigned int G_h01_4262;
extern unsigned int G_h01_4264[6];
extern struct AnimalFacts G_h01_4272[32];
extern struct ShownAnimal G_h01_4332[3];
extern char G_h01_4270;
extern unsigned char G_h01_4188;
extern unsigned char G_h01_41F4;
unsigned char F_h09_1924();
extern char G_h01_1626[1];
extern char G_h01_1666[1];
extern struct Sprite G_h01_3ACA;
extern struct Sprite G_h01_3B00;
extern struct Sprite G_h01_3B36;
extern struct Sprite G_h01_3B6C;
extern struct Sprite G_h01_3BA2;
extern struct Sprite G_h01_3BD8;
extern struct Sprite G_h01_3C0E;
extern struct Sprite G_h01_3C44;
extern struct Sprite G_h01_3C7A;
extern struct Sprite G_h01_3CB0;
extern struct Sprite G_h01_3CE6;
extern struct Sprite G_h01_3D1C;
extern struct Sprite G_h01_3D52;
extern struct Sprite G_h01_3D88;
extern struct Sprite G_h01_3DBE;
extern struct Sprite G_h01_3DF4;
extern struct Sprite G_h01_3E2A;
extern struct Sprite G_h01_3E60;
extern struct Sprite G_h01_3E96;
extern struct Sprite G_h01_3ECC;
extern struct Sprite G_h01_3F02;
extern struct Sprite G_h01_3F38;
extern struct Sprite G_h01_3F6E;
extern struct Sprite G_h01_3FA4;
extern struct Sprite G_h01_3FDA;
extern struct Sprite G_h01_4010;
extern struct Sprite G_h01_4046;
extern struct Sprite G_h01_407C;
extern struct Sprite G_h01_40B2;
extern struct Sprite G_h01_40E8;
extern struct Sprite G_h01_4154;
extern struct Sprite G_h01_411E;
extern struct Sprite G_h01_418A;
extern struct Sprite G_h01_41C0;
extern struct Sprite G_h01_41F6;
extern struct Sprite G_h01_422C;
#define DRAW_PICTURE_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, PICTURE_HEIGHT, 192L, 255L, 0L)

/* One roll of film. Returns 1 when a rare animal is on it. */
recovered(place)
int place;
{
    int key;
    unsigned int i;
    char passes_a_round;
    int hand_places[6];
    char taken[FILM];
    struct Point album_places[FILM];
    char animal;
    long main_archive;
    int passes;
    char clock_runs;
    int unused;
    char unused_too;
    int taken_count;
    struct AnimalFacts *facts;
    int has_rare_animal;
    int is_over;
    char has_startled;

    has_rare_animal = 0;
    is_over = 0;
    has_startled = 0;
    clock_runs = 0;
    unused_too = 0;
    taken_count = 0;
    animal = 0;

    G_h01_4706 = 0;
    F_h00_4EC6();
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h00_0FDE(2);
    F_h00_4D04(10);
    main_archive = G_h01_46DA;
    F_h00_0FDE(2);
    G_h01_46DA = F_h00_86DC("DT2:ps.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    i = F_h00_463E() & 15;

    switch (place) {
    case 1:
        if (i < 5)
            G_h01_4262 = RARE(BEAR);
        else if (i < 10)
            G_h01_4262 = RARE(MOOSE_1);
        else
            G_h01_4262 = RARE(LYNX_2);
        break;
    case 2:
        if (i < 2)
            G_h01_4262 = RARE(GORILLA);
        else if (i < 4)
            G_h01_4262 = RARE(BEAR);
        else if (i < 6)
            G_h01_4262 = RARE(LYNX_2);
        else if (i < 8)
            G_h01_4262 = RARE(LLAMA);
        else if (i < 10)
            G_h01_4262 = RARE(TIGER_1);
        else if (i < FILM)
            G_h01_4262 = RARE(ZEBRA_2);
        else
            G_h01_4262 = RARE(ELEPHANT_2);
        break;
    case 3:
        if (i & 1)
            G_h01_4262 = RARE(LLAMA);
        else
            G_h01_4262 = RARE(MONKEY);
        break;
    case 4:
        if (i < 3)
            G_h01_4262 = RARE(RHINOCEROS_1);
        else if (i < 6)
            G_h01_4262 = RARE(RHINOCEROS_2);
        else if (i < 9)
            G_h01_4262 = RARE(ELEPHANT_1);
        else if (i < FILM)
            G_h01_4262 = RARE(ELEPHANT_2);
        else if (i < 15)
            G_h01_4262 = RARE(ZEBRA_1);
        else
            G_h01_4262 = RARE(ZEBRA_2);
        break;
    case 5:
        if (i < 3)
            G_h01_4262 = RARE(RHINOCEROS_1);
        else if (i < 6)
            G_h01_4262 = RARE(RHINOCEROS_2);
        else if (i < 9)
            G_h01_4262 = RARE(ELEPHANT_1);
        else if (i < FILM)
            G_h01_4262 = RARE(ELEPHANT_2);
        else if (i < 15)
            G_h01_4262 = RARE(TIGER_1);
        else
            G_h01_4262 = RARE(TIGER_2);
        break;
    case 0:
    case 6:
    default:
        if (i < 5)
            G_h01_4262 = RARE(GORILLA);
        else if (i < 10)
            G_h01_4262 = RARE(MONKEY);
        else if (i < 13)
            G_h01_4262 = RARE(TIGER_1);
        else
            G_h01_4262 = RARE(TIGER_2);
        break;
    }

    G_h01_5E5E = 1;
    passes = 0;
    hand_places[0] = 118;
    hand_places[1] = 126;
    hand_places[2] = 120;
    hand_places[3] = 125;
    hand_places[4] = 178;
    hand_places[5] = 112;
    album_places[0].x = 70;
    album_places[0].y = 50;
    album_places[1].x = 142;
    album_places[1].y = 49;
    album_places[2].x = 218;
    album_places[2].y = 51;
    album_places[3].x = 284;
    album_places[3].y = 51;
    album_places[4].x = 72;
    album_places[4].y = 109;
    album_places[5].x = 142;
    album_places[5].y = 108;
    album_places[6].x = 217;
    album_places[6].y = 108;
    album_places[7].x = 286;
    album_places[7].y = 108;
    album_places[8].x = 69;
    album_places[8].y = 166;
    album_places[9].x = 144;
    album_places[9].y = 166;
    album_places[10].x = 219;
    album_places[10].y = 164;
    album_places[11].x = 290;
    album_places[11].y = 164;

    for (i = 0; i < FILM; i++)
        taken[i] = 0;
    for (i = 0; i < 6; i++)
        G_h01_4264[i] = 0;

    F_h00_0FDE(2);
    F_h00_291E(0, G_h01_46CE);
    F_h00_291E(1, &G_h01_3ACA);
    G_h01_3ACA.x = 3;
    G_h01_3ACA.y = 63;
    F_h00_291E(2, &G_h01_3B00);
    G_h01_3B00.x = 1;
    G_h01_3B00.y = 90;
    F_h00_291E(3, &G_h01_3B36);
    G_h01_3B36.x = 41;
    G_h01_3B36.y = 120;
    F_h00_291E(4, &G_h01_3B6C);
    G_h01_3B6C.x = 70;
    G_h01_3B6C.y = 47;
    F_h00_291E(5, &G_h01_3BA2);
    G_h01_3BA2.x = 140;
    G_h01_3BA2.y = 47;
    F_h00_291E(6, &G_h01_3BD8);
    G_h01_3BD8.x = 141;
    G_h01_3BD8.y = 53;
    F_h00_291E(7, &G_h01_3C0E);
    G_h01_3C0E.x = 141;
    G_h01_3C0E.y = 99;
    F_h00_291E(8, &G_h01_3C44);
    G_h01_3C44.x = 182;
    G_h01_3C44.y = 62;
    F_h00_291E(9, &G_h01_3C7A);
    G_h01_3C7A.x = 249;
    G_h01_3C7A.y = 71;
    F_h00_291E(10, &G_h01_3CB0);
    G_h01_3CB0.x = 274;
    G_h01_3CB0.y = 67;
    F_h00_291E(11, &G_h01_3CE6);
    G_h01_3CE6.x = 232;
    G_h01_3CE6.y = 113;
    F_h00_291E(12, &G_h01_3D1C);
    G_h01_3D1C.x = 217;
    G_h01_3D1C.y = 138;
    F_h00_291E(13, &G_h01_3D52);
    G_h01_3D52.x = 238;
    G_h01_3D52.y = 28;

    F_h09_18D0(place);
    F_h00_0FDE(2);

    for (i = 0; i < 6; i++) {
        if (i > 0 && G_h01_4264[i] == G_h01_4264[0])
            continue;
        switch (G_h01_4264[i]) {
        case GORILLA:
            F_h00_291E(14, &G_h01_3D88);
            break;
        case BEAR:
            F_h00_291E(15, &G_h01_3DBE);
            break;
        case MONKEY:
            F_h00_291E(16, &G_h01_3DF4);
            break;
        case ELEPHANT_1:
            F_h00_291E(17, &G_h01_3E2A);
            break;
        case ELEPHANT_2:
            F_h00_291E(18, &G_h01_3E60);
            break;
        case LLAMA:
            F_h00_291E(19, &G_h01_3E96);
            break;
        case LYNX_1:
            F_h00_291E(20, &G_h01_3ECC);
            break;
        case LYNX_2:
            F_h00_291E(21, &G_h01_3F02);
            break;
        case RHINOCEROS_1:
            F_h00_291E(22, &G_h01_3F38);
            break;
        case RHINOCEROS_2:
            F_h00_291E(23, &G_h01_3F6E);
            break;
        case TIGER_1:
            F_h00_291E(24, &G_h01_3FA4);
            break;
        case TIGER_2:
            F_h00_291E(25, &G_h01_3FDA);
            break;
        case ZEBRA_1:
            F_h00_291E(26, &G_h01_4010);
            break;
        case ZEBRA_2:
            F_h00_291E(27, &G_h01_4046);
            break;
        case MOOSE_1:
            F_h00_291E(28, &G_h01_407C);
            break;
        case MOOSE_2:
            F_h00_291E(29, &G_h01_40B2);
            break;
        }
    }

    F_h00_291E(G_h01_4262, &G_h01_40E8);
    F_h00_291E(46, &G_h01_4154);
    G_h01_4154.x = 117;
    G_h01_4154.y = 112;
    G_h01_4188 = AIM_AHEAD;
    F_h00_291E(47, &G_h01_418A);
    G_h01_418A.x = 8;
    G_h01_418A.y = 176;
    F_h00_291E(48, &G_h01_41C0);
    G_h01_41C0.x = 8;
    G_h01_41C0.y = 176;
    G_h01_41F4 = 0;
    F_h00_291E(49, &G_h01_41F6);
    G_h01_41F6.frame = 1;
    G_h01_41F6.x = hand_places[G_h01_4188 * 2];
    G_h01_41F6.y = hand_places[G_h01_4188 * 2 + 1];
    F_h00_291E(50, &G_h01_422C);
    G_h01_422C.x = 272;
    G_h01_422C.y = 178;
    F_h00_57D2(NO_SOUND);
    G_h01_4270 = FILM;

    for (i = 0; i < 3; i++) {
        G_h01_4332[i].place = 0;
        G_h01_4332[i].animal = 0;
    }

    facts = G_h01_4272;
    for (i = 0; i <= ANIMALS - 1; i++, facts++) {
        switch (i + 14) {
        case GORILLA:
        case RARE(GORILLA):
            facts->places = 12;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case BEAR:
        case RARE(BEAR):
            facts->places = 12;
            facts->anchor_x = 48;
            facts->anchor_y = 46;
            break;
        case MONKEY:
        case RARE(MONKEY):
            facts->places = 12;
            facts->anchor_x = 32;
            facts->anchor_y = 32;
            break;
        case ELEPHANT_1:
        case RARE(ELEPHANT_1):
            facts->places = 2;
            facts->anchor_x = 64;
            facts->anchor_y = 62;
            break;
        case ELEPHANT_2:
        case RARE(ELEPHANT_2):
            facts->places = 1;
            facts->anchor_x = 64;
            facts->anchor_y = 62;
            break;
        case LLAMA:
        case RARE(LLAMA):
            facts->places = 4;
            facts->anchor_x = 32;
            facts->anchor_y = 32;
            break;
        case LYNX_2:
        case RARE(LYNX_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case RHINOCEROS_1:
        case RARE(RHINOCEROS_1):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 45;
            break;
        case RHINOCEROS_2:
        case RARE(RHINOCEROS_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 45;
            break;
        case TIGER_1:
        case ZEBRA_1:
        case RARE(TIGER_1):
        case RARE(ZEBRA_1):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case LYNX_1:
        case TIGER_2:
        case ZEBRA_2:
        case RARE(LYNX_1):
        case RARE(TIGER_2):
        case RARE(ZEBRA_2):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 48;
            break;
        case MOOSE_1:
        case RARE(MOOSE_1):
            facts->places = 1;
            facts->anchor_x = 48;
            facts->anchor_y = 44;
            break;
        case MOOSE_2:
        case RARE(MOOSE_2):
            facts->places = 2;
            facts->anchor_x = 48;
            facts->anchor_y = 44;
            break;
        default:
            break;
        }
    }

    if (G_h01_46E0 == 0)
        passes_a_round = 50;
    else if (G_h01_46E0 == 1)
        passes_a_round = 40;
    else
        passes_a_round = 30;

    G_h01_2C26 = 0;
    G_h01_2C2C = 0;
    F_h00_330E();
    F_h00_8BC8(G_h01_46CA, 0L);
    DRAW_PICTURE_BACKGROUND();
    F_h09_19D4((int)clock_runs);
    F_h09_1B1C();
    F_h00_34E0(&G_h01_4154);
    G_h01_41F6.frame = G_h01_4188;
    G_h01_41F6.x = hand_places[G_h01_4188 * 2];
    G_h01_41F6.y = hand_places[G_h01_4188 * 2 + 1];
    F_h00_34E0(&G_h01_41F6);
    F_h00_307C();
    G_h01_46D6 = G_h01_1626;
    F_h00_31AA(G_h01_1626);
    F_h00_8BC8(G_h01_46CA, 0L);
    F_h00_435E();

    while (!is_over) {
        key = 0;
        key = F_h00_4376();
        F_h00_435E();
        DRAW_PICTURE_BACKGROUND();
        F_h09_19D4((int)clock_runs);
        if (G_h01_4332[G_h01_4188].place == 0)
            has_startled = 0;
        if (!has_startled && (key & FIRE)) {
            key = 0;
            F_h00_57D2(106);
            G_h01_4270--;
            if (G_h01_4270 < 0)
                break;
            if (!has_startled) {
                if (!(G_h01_4332[(long)G_h01_4188].frame >=
                      F_h09_1924(&G_h01_4332[G_h01_4188]))) {
                    F_h09_1956(&G_h01_4332[G_h01_4188]);
                    taken[taken_count] = (char)G_h01_4332[G_h01_4188].animal;
                    if (taken[taken_count] == G_h01_4262)
                        F_h00_57D2(108);
                    else if (taken[i] != 0)
                        F_h00_57D2(107);
                    has_startled = 1;
                }
            }
            taken_count++;
            unused = G_h01_4332[G_h01_4188].place;
            for (i = 0; i < 4; i++) {
                F_h00_8BC8(G_h01_46CA, 0L);
                DRAW_PICTURE_BACKGROUND();
                F_h09_19D4((int)clock_runs);
                F_h09_1B1C();
                F_h00_34E0(&G_h01_4154);
                if (unused)
                    ;
                if (i == 0) {
                    F_h00_3178(G_h01_1666);
                    F_h00_30F0();
                    F_h00_307C();
                    G_h01_46D6 = G_h01_1626;
                    F_h00_31AA(G_h01_1626);
                } else {
                    F_h00_307C();
                }
            }
            continue;
        }

        {
            if ((key & DIRECTION) == UP_LEFT || (key & DIRECTION) == LEFT) {
                key = 0;
                if (G_h01_4188 != AIM_LEFT)
                    F_h00_57D2(109);
                G_h01_4188 = AIM_LEFT;
            } else if ((key & DIRECTION) == UP_RIGHT || (key & DIRECTION) == RIGHT) {
                key = 0;
                if (G_h01_4188 != AIM_RIGHT)
                    F_h00_57D2(109);
                G_h01_4188 = AIM_RIGHT;
            } else if ((key & DIRECTION) == UP) {
                key = 0;
                if (G_h01_4188 != AIM_AHEAD)
                    F_h00_57D2(109);
                G_h01_4188 = AIM_AHEAD;
            }
        }
        F_h09_1B1C();
        F_h00_34E0(&G_h01_4154);
        G_h01_41F6.frame = G_h01_4188;
        G_h01_41F6.x = hand_places[G_h01_4188 * 2];
        G_h01_41F6.y = hand_places[G_h01_4188 * 2 + 1];
        F_h00_34E0(&G_h01_41F6);
        F_h00_307C();
        {
            if (passes++ > passes_a_round) {
                passes = 0;
                if (clock_runs)
                    G_h01_41F4++;
                else
                    clock_runs = 1;
            }
        }
        if (G_h01_4270 <= 0 || G_h01_41F4 > 10)
            is_over = 1;
    }

    FREE_SPRITE(G_h01_3ACA);
    FREE_SPRITE(G_h01_3B00);
    FREE_SPRITE(G_h01_3B36);
    FREE_SPRITE(G_h01_3B6C);
    FREE_SPRITE(G_h01_3BA2);
    FREE_SPRITE(G_h01_3BD8);
    FREE_SPRITE(G_h01_3C0E);
    FREE_SPRITE(G_h01_3C44);
    FREE_SPRITE(G_h01_3C7A);
    FREE_SPRITE(G_h01_3CB0);
    FREE_SPRITE(G_h01_3CE6);
    FREE_SPRITE(G_h01_3D1C);
    FREE_SPRITE(G_h01_3D52);
    F_h00_4EC6();
    F_h00_8BC8(G_h01_46CA, 0L);

    for (i = 0; i < ANIMALS; i++) {
        switch (i + 14) {
        case MONKEY:
        case ELEPHANT_1:
        case ELEPHANT_2:
        case LLAMA:
        case RARE(MONKEY):
        case RARE(ELEPHANT_1):
        case RARE(ELEPHANT_2):
        case RARE(LLAMA):
            break;
        default:
            G_h01_4272[i].anchor_x = 44;
            G_h01_4272[i].anchor_y = 44;
            break;
        }
    }

    for (i = 0; i < FILM; i++) {
        if (taken[i] == G_h01_4262)
            animal = G_h01_4262 - 16;
        else
            animal = taken[i];
        switch ((int)animal) {
        case GORILLA:
            G_h01_3D88.x = album_places[i].x - G_h01_4272[0].anchor_x;
            G_h01_3D88.y = album_places[i].y - G_h01_4272[0].anchor_y;
            G_h01_3D88.frame = 0;
            F_h00_34E0(&G_h01_3D88);
            break;
        case BEAR:
            G_h01_3DBE.x = album_places[i].x - G_h01_4272[1].anchor_x;
            G_h01_3DBE.y = album_places[i].y - G_h01_4272[1].anchor_y;
            G_h01_3DBE.frame = 0;
            F_h00_34E0(&G_h01_3DBE);
            break;
        case MONKEY:
            G_h01_3DF4.x = album_places[i].x - G_h01_4272[2].anchor_x;
            G_h01_3DF4.y = album_places[i].y - G_h01_4272[2].anchor_y;
            G_h01_3DF4.frame = 0;
            F_h00_34E0(&G_h01_3DF4);
            break;
        case ELEPHANT_1:
            G_h01_3E2A.x = album_places[i].x - G_h01_4272[3].anchor_x + 8;
            G_h01_3E2A.y = album_places[i].y - G_h01_4272[3].anchor_y + 8;
            G_h01_3E2A.frame = 0;
            F_h00_34E0(&G_h01_3E2A);
            break;
        case ELEPHANT_2:
            G_h01_3E60.x = album_places[i].x - G_h01_4272[4].anchor_x + 8;
            G_h01_3E60.y = album_places[i].y - G_h01_4272[4].anchor_y + 8;
            G_h01_3E60.frame = 0;
            F_h00_34E0(&G_h01_3E60);
            break;
        case LLAMA:
            G_h01_3E96.x = album_places[i].x - G_h01_4272[5].anchor_x;
            G_h01_3E96.y = album_places[i].y - G_h01_4272[5].anchor_y;
            G_h01_3E96.frame = 0;
            F_h00_34E0(&G_h01_3E96);
            break;
        case LYNX_1:
            G_h01_3ECC.x = album_places[i].x - G_h01_4272[6].anchor_x;
            G_h01_3ECC.y = album_places[i].y - G_h01_4272[6].anchor_y;
            G_h01_3ECC.frame = 0;
            F_h00_34E0(&G_h01_3ECC);
            break;
        case LYNX_2:
            G_h01_3F02.x = album_places[i].x - G_h01_4272[7].anchor_x;
            G_h01_3F02.y = album_places[i].y - G_h01_4272[7].anchor_y;
            G_h01_3F02.frame = 0;
            F_h00_34E0(&G_h01_3F02);
            break;
        case RHINOCEROS_1:
            G_h01_3F38.x = album_places[i].x - G_h01_4272[8].anchor_x;
            G_h01_3F38.y = album_places[i].y - G_h01_4272[8].anchor_y;
            G_h01_3F38.frame = 0;
            F_h00_34E0(&G_h01_3F38);
            break;
        case RHINOCEROS_2:
            G_h01_3F6E.x = album_places[i].x - G_h01_4272[9].anchor_x;
            G_h01_3F6E.y = album_places[i].y - G_h01_4272[9].anchor_y;
            G_h01_3F6E.frame = 0;
            F_h00_34E0(&G_h01_3F6E);
            break;
        case TIGER_1:
            G_h01_3FA4.x = album_places[i].x - G_h01_4272[10].anchor_x;
            G_h01_3FA4.y = album_places[i].y - G_h01_4272[10].anchor_y;
            G_h01_3FA4.frame = 0;
            F_h00_34E0(&G_h01_3FA4);
            break;
        case TIGER_2:
            G_h01_3FDA.x = album_places[i].x - G_h01_4272[11].anchor_x;
            G_h01_3FDA.y = album_places[i].y - G_h01_4272[11].anchor_y;
            G_h01_3FDA.frame = 0;
            F_h00_34E0(&G_h01_3FDA);
            break;
        case ZEBRA_1:
            G_h01_4010.x = album_places[i].x - G_h01_4272[12].anchor_x;
            G_h01_4010.y = album_places[i].y - G_h01_4272[12].anchor_y;
            G_h01_4010.frame = 0;
            F_h00_34E0(&G_h01_4010);
            break;
        case ZEBRA_2:
            G_h01_4046.x = album_places[i].x - G_h01_4272[13].anchor_x;
            G_h01_4046.y = album_places[i].y - G_h01_4272[13].anchor_y;
            G_h01_4046.frame = 0;
            F_h00_34E0(&G_h01_4046);
            break;
        case MOOSE_1:
            G_h01_407C.x = album_places[i].x - G_h01_4272[14].anchor_x;
            G_h01_407C.y = album_places[i].y - G_h01_4272[14].anchor_y;
            G_h01_407C.frame = 0;
            F_h00_34E0(&G_h01_407C);
            break;
        case MOOSE_2:
            G_h01_40B2.x = album_places[i].x - G_h01_4272[15].anchor_x;
            G_h01_40B2.y = album_places[i].y - G_h01_4272[15].anchor_y;
            G_h01_40B2.frame = 0;
            F_h00_34E0(&G_h01_40B2);
            break;
        default:
            break;
        }

        if (taken[i] == G_h01_4262) {
            G_h01_40E8.x =
                album_places[i].x - G_h01_4272[G_h01_4262 - 14].anchor_x;
            G_h01_40E8.y =
                album_places[i].y - G_h01_4272[G_h01_4262 - 14].anchor_y;
            if (G_h01_4262 == RARE(ELEPHANT_1) || G_h01_4262 == RARE(ELEPHANT_2)) {
                G_h01_40E8.x += 8;
                G_h01_40E8.y += 8;
            }
            G_h01_40E8.frame = 0;
            if (G_h01_4262 == RARE(GORILLA))
                G_h01_40E8.frame = 1;
            F_h00_34E0(&G_h01_40E8);
        }
    }

    for (i = 0; i < 6; i++) {
        if (i > 0 && G_h01_4264[i] == G_h01_4264[0])
            continue;
        switch (G_h01_4264[i]) {
        case GORILLA:
            FREE_SPRITE(G_h01_3D88);
            break;
        case BEAR:
            FREE_SPRITE(G_h01_3DBE);
            break;
        case MONKEY:
            FREE_SPRITE(G_h01_3DF4);
            break;
        case ELEPHANT_1:
            FREE_SPRITE(G_h01_3E2A);
            break;
        case ELEPHANT_2:
            FREE_SPRITE(G_h01_3E60);
            break;
        case LLAMA:
            FREE_SPRITE(G_h01_3E96);
            break;
        case LYNX_1:
            FREE_SPRITE(G_h01_3ECC);
            break;
        case LYNX_2:
            FREE_SPRITE(G_h01_3F02);
            break;
        case RHINOCEROS_1:
            FREE_SPRITE(G_h01_3F38);
            break;
        case RHINOCEROS_2:
            FREE_SPRITE(G_h01_3F6E);
            break;
        case TIGER_1:
            FREE_SPRITE(G_h01_3FA4);
            break;
        case TIGER_2:
            FREE_SPRITE(G_h01_3FDA);
            break;
        case ZEBRA_1:
            FREE_SPRITE(G_h01_4010);
            break;
        case ZEBRA_2:
            FREE_SPRITE(G_h01_4046);
            break;
        case MOOSE_1:
            FREE_SPRITE(G_h01_407C);
            break;
        case MOOSE_2:
            FREE_SPRITE(G_h01_40B2);
            break;
        }
    }

    FREE_SPRITE(G_h01_40E8);
    FREE_SPRITE(G_h01_4154);
    FREE_SPRITE(G_h01_418A);
    FREE_SPRITE(G_h01_41C0);
    FREE_SPRITE(G_h01_41F6);
    FREE_SPRITE(G_h01_422C);
    F_h00_330E();
    F_h00_0FDE(2);
    F_h00_291E(51, &G_h01_411E);
    G_h01_411E.x = 0;
    G_h01_411E.y = 0;
    G_h01_411E.frame = 0;
    F_h00_34E0(&G_h01_411E);
    FREE_SPRITE(G_h01_411E);

    for (i = 0; i < FILM; i++) {
        if (taken[i] == G_h01_4262) {
            F_h00_35DC(album_places[i].x - 38, album_places[i].y + 3, "$", 0, 0);
            F_h00_09C0(album_places[i].x - 30, album_places[i].y + 3, 500L, 0, 0, 0);
            G_h01_4706 += 500;
            has_rare_animal = 1;
        } else if (taken[i] != 0) {
            F_h00_35DC(album_places[i].x - 38, album_places[i].y + 3, "$", 0, 0);
            F_h00_09C0(album_places[i].x - 30, album_places[i].y + 3, 50L, 0, 0, 0);
            G_h01_4706 += 50;
        }
    }

    F_h00_35DC(144, 184, "$", 0, 0);
    F_h00_09C0(152, 184, G_h01_4706, 0, 0, 0);
    G_h01_46E6 += G_h01_4706;
    F_h00_307C();
    G_h01_46D6 = G_h01_1626;
    F_h00_31AA(G_h01_1626);
    F_h00_435E();
    F_h00_134C(40);
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
    if (has_rare_animal)
        G_h01_4524[G_h01_46E3].player_has_treasure = 1;
    G_h01_46E1++;
    return has_rare_animal;
}

struct Row {
    int animals[5];
};
extern unsigned int G_h01_4262;
extern unsigned int G_h01_4264[6];
extern struct Row G_h01_12C0[6];

/* The rare animal of this place is among them in its common form, too. */
F_h09_18D0(place)
int place;
{
    unsigned int i;

    G_h01_4264[0] = G_h01_4262 - 16;
    i = 1;
    do {
        G_h01_4264[i] = G_h01_12C0[place - 1].animals[i - 1];
        ++i;
    } while (i < 6);
}

#define MONKEY 16
#define RARE(animal) (animal + 16)
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};

/* An animal that already shows this frame cannot be startled again. */
unsigned char F_h09_1924(shown)
struct ShownAnimal *shown;
{
    if (!shown->place)
        return 0;
    if (shown->animal == MONKEY || shown->animal == RARE(MONKEY))
        return 4;
    return 3;
}

#define MONKEY 16
#define LLAMA 19
#define RARE(animal) (animal + 16)
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};

F_h09_1956(shown)
struct ShownAnimal *shown;
{
    if (shown->animal == MONKEY || shown->animal == RARE(MONKEY)) {
        shown->ticks = 1;
        shown->frame = 4;
    } else if (shown->animal == LLAMA || shown->animal == RARE(LLAMA)) {
        shown->ticks = 0;
        shown->step = 0;
        shown->frame = 3;
    } else {
        shown->ticks = 1;
        shown->frame = 3;
    }
}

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
#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_34E0();
extern int F_h00_09C0();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
extern char G_h01_4270;
extern struct Sprite G_h01_418A;
extern struct Sprite G_h01_41C0;
extern struct Sprite G_h01_422C;

F_h09_19D4(clock_runs)
char clock_runs;
{
    *G_h01_5370 = 4;
    DRAW_LINE(0, 176, 319, 176);
    DRAW_LINE(0, 199, 319, 199);
    DRAW_LINE(0, 176, 0, 199);
    DRAW_LINE(319, 176, 319, 199);
    F_h00_34E0(&G_h01_418A);
    if (clock_runs)
        F_h00_34E0(&G_h01_41C0);
    F_h00_34E0(&G_h01_422C);
    F_h00_09C0(300, 183, (long)G_h01_4270, 1, 0, 1);
}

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
#define GORILLA 14
#define BEAR 15
#define MONKEY 16
#define ELEPHANT_1 17
#define ELEPHANT_2 18
#define LLAMA 19
#define LYNX_1 20
#define LYNX_2 21
#define RHINOCEROS_1 22
#define RHINOCEROS_2 23
#define TIGER_1 24
#define TIGER_2 25
#define ZEBRA_1 26
#define ZEBRA_2 27
#define MOOSE_1 28
#define MOOSE_2 29
#define RARE(animal) (animal + 16)
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};
extern struct ShownAnimal G_h01_4332[3];
extern char G_h01_7192;
extern unsigned char G_h01_41F4;
extern struct Sprite G_h01_3D88;
extern struct Sprite G_h01_3DBE;
extern struct Sprite G_h01_3DF4;
extern struct Sprite G_h01_3E2A;
extern struct Sprite G_h01_3E60;
extern struct Sprite G_h01_3E96;
extern struct Sprite G_h01_3ECC;
extern struct Sprite G_h01_3F02;
extern struct Sprite G_h01_3F38;
extern struct Sprite G_h01_3F6E;
extern struct Sprite G_h01_3FA4;
extern struct Sprite G_h01_3FDA;
extern struct Sprite G_h01_4010;
extern struct Sprite G_h01_4046;
extern struct Sprite G_h01_407C;
extern struct Sprite G_h01_40B2;
extern struct Sprite G_h01_40E8;

/* A new animal comes to each empty side by chance, more often as the time runs out. Each kind has its own
 * way to come out, to look around and to leave; the later it is, the sooner it leaves. */
F_h09_1B1C()
{
    int i;
    int left_is_taken;
    int middle_is_taken;
    int right_is_taken;
    int chance;
    register struct ShownAnimal *shown;

    left_is_taken = 0;
    middle_is_taken = 0;
    right_is_taken = 0;
    for (i = 0; i < 3; i++) {
        if ((G_h01_4332)[i].place) {
            if (i == 0)
                left_is_taken = 1;
            else if (i == 1)
                middle_is_taken = 1;
            else
                right_is_taken = 1;
        }
    }

    if (G_h01_41F4 > 8) {
        if (G_h01_46E0 < 2) {
            G_h01_7192 = 25;
            chance = 90;
        } else {
            G_h01_7192 = 15;
            chance = 80;
        }
    } else if (G_h01_41F4 > 2) {
        if (G_h01_46E0 < 2) {
            G_h01_7192 = 40;
            chance = 35;
        } else {
            G_h01_7192 = 20;
            chance = 20;
        }
    } else {
        if (G_h01_46E0 < 2) {
            G_h01_7192 = 50;
            chance = 15;
        } else {
            G_h01_7192 = 25;
            chance = 8;
        }
    }

    if (!left_is_taken && (unsigned)F_h00_463E() % 100 < chance)
        F_h09_298E(0);
    if (!right_is_taken && (unsigned)F_h00_463E() % 100 < chance)
        F_h09_298E(2);
    if (!middle_is_taken && (unsigned)F_h00_463E() % 100 < chance)
        F_h09_298E(1);

    shown = G_h01_4332;
    for (i = 0; i < 3; i++, shown++) {
        if (!shown->place)
            continue;
        switch (shown->animal) {
        case GORILLA:
        case RARE(GORILLA):
            if (shown->animal == GORILLA)
                F_h09_26C6(shown, &G_h01_3D88);
            else
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 0)
                        shown->frame = 1;
                    else
                        shown->place = 0;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step == 2 && G_h01_41F4 > 5)
                        shown->place = 0;
                    else if (shown->step == 2) {
                        shown->step = 0;
                        shown->frame = 0;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case BEAR:
        case RARE(BEAR):
            F_h09_26C6(shown, &G_h01_3DBE);
            if (shown->animal == RARE(BEAR))
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->place = 0;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 0;
                    shown->step = 2;
                }
                break;
            case 2:
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 7;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case MONKEY:
        case RARE(MONKEY):
            F_h09_26C6(shown, &G_h01_3DF4);
            if (shown->animal == RARE(MONKEY))
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2 && G_h01_41F4 > 5)
                        shown->place = 0;
                    else if (shown->step == 2)
                        shown->frame = 3;
                    else if (shown->step == 3) {
                        shown->frame = 2;
                        shown->step = 4;
                    } else if (shown->step == 5)
                        shown->place = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->step = 2;
                        shown->frame = 1;
                    } else if (shown->step == 4) {
                        shown->step = 5;
                        shown->frame = 1;
                    }
                }
                break;
            case 3:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 3;
                }
                break;
            case 4:
            case 5:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 5)
                        shown->place = 0;
                }
                break;
            }
            break;
        case ELEPHANT_1:
        case ELEPHANT_2:
        case RARE(ELEPHANT_1):
        case RARE(ELEPHANT_2):
            if (shown->animal == ELEPHANT_2)
                F_h09_26C6(shown, &G_h01_3E60);
            else if (shown->animal == RARE(ELEPHANT_2))
                F_h09_26C6(shown, &G_h01_40E8);
            else if (shown->animal == ELEPHANT_1)
                F_h09_26C6(shown, &G_h01_3E2A);
            else
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 1;
                        shown->step = 2;
                        if (G_h01_41F4 > 5)
                            shown->place = 0;
                    } else
                        shown->place = 0;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case LLAMA:
        case RARE(LLAMA):
            if (shown->animal == LLAMA)
                F_h09_26C6(shown, &G_h01_3E96);
            else
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->frame = 2;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 0;
                        shown->step = 2;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0)
                    shown->place = 0;
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 0;
                    if (++shown->frame > 4) {
                        shown->frame = 3;
                        if (++shown->step > 7)
                            shown->place = 0;
                    }
                }
                break;
            }
            break;
        case LYNX_1:
        case LYNX_2:
        case RARE(LYNX_1):
        case RARE(LYNX_2):
            if (shown->animal == LYNX_1 || shown->animal == RARE(LYNX_1)) {
                F_h09_26C6(shown, &G_h01_3ECC);
                if (shown->animal == RARE(LYNX_1))
                    F_h09_26C6(shown, &G_h01_40E8);
            } else {
                F_h09_26C6(shown, &G_h01_3F02);
                if (shown->animal == RARE(LYNX_2))
                    F_h09_26C6(shown, &G_h01_40E8);
            }
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 4)
                        shown->step = 5;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && G_h01_41F4 > 5)
                        shown->place = 0;
                    else if (shown->step == 3) {
                        shown->frame = 0;
                        shown->step = 4;
                    } else if (shown->step == 5)
                        shown->place = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step++;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case RHINOCEROS_1:
        case RHINOCEROS_2:
        case RARE(RHINOCEROS_1):
        case RARE(RHINOCEROS_2):
            if (shown->animal == RHINOCEROS_1 || shown->animal == RARE(RHINOCEROS_1)) {
                F_h09_26C6(shown, &G_h01_3F38);
                if (shown->animal == RARE(RHINOCEROS_1))
                    F_h09_26C6(shown, &G_h01_40E8);
            } else {
                F_h09_26C6(shown, &G_h01_3F6E);
                if (shown->animal == RARE(RHINOCEROS_2))
                    F_h09_26C6(shown, &G_h01_40E8);
            }
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step > 0)
                        shown->frame = 1;
                    else
                        shown->place = 0;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && G_h01_41F4 > 5)
                        shown->place = 0;
                    else if (shown->step == 2) {
                        shown->step = 0;
                        shown->frame = 0;
                    } else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case TIGER_1:
        case TIGER_2:
        case MOOSE_1:
        case MOOSE_2:
        case RARE(TIGER_1):
        case RARE(TIGER_2):
        case RARE(MOOSE_1):
        case RARE(MOOSE_2):
            if (shown->animal == TIGER_2)
                F_h09_26C6(shown, &G_h01_3FDA);
            else if (shown->animal == RARE(TIGER_2))
                F_h09_26C6(shown, &G_h01_40E8);
            else if (shown->animal == TIGER_1)
                F_h09_26C6(shown, &G_h01_3FA4);
            else if (shown->animal == RARE(TIGER_1))
                F_h09_26C6(shown, &G_h01_40E8);
            else if (shown->animal == MOOSE_1)
                F_h09_26C6(shown, &G_h01_407C);
            else if (shown->animal == RARE(MOOSE_1))
                F_h09_26C6(shown, &G_h01_40E8);
            else if (shown->animal == MOOSE_2)
                F_h09_26C6(shown, &G_h01_40B2);
            else
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 2)
                        shown->place = 0;
                    else
                        shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    shown->ticks = 1;
                    if (shown->step > 1 && G_h01_41F4 > 5)
                        shown->place = 0;
                    else if (shown->step == 2)
                        shown->frame = 0;
                    else
                        shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                    shown->step = 2;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        case ZEBRA_1:
        case ZEBRA_2:
        case RARE(ZEBRA_1):
        case RARE(ZEBRA_2):
            if (shown->animal == ZEBRA_2)
                F_h09_26C6(shown, &G_h01_4046);
            else if (shown->animal == RARE(ZEBRA_2))
                F_h09_26C6(shown, &G_h01_40E8);
            else if (shown->animal == ZEBRA_1)
                F_h09_26C6(shown, &G_h01_4010);
            else
                F_h09_26C6(shown, &G_h01_40E8);
            F_h09_28A0(shown->place);
            switch (shown->frame) {
            case 0:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    shown->frame = 1;
                }
                break;
            case 1:
                if (--shown->ticks == 0) {
                    if (shown->step == 2 && G_h01_41F4 > 5)
                        shown->place = 0;
                    shown->ticks = 1;
                    shown->frame = 2;
                }
                break;
            case 2:
                if (--shown->ticks < 0) {
                    shown->ticks = 1;
                    if (shown->step == 1) {
                        shown->frame = 1;
                        shown->step = 2;
                    } else
                        shown->place = 0;
                }
                break;
            case 3:
            case 4:
                if (--shown->ticks < 0) {
                    shown->ticks = 3;
                    if (++shown->frame > 4)
                        shown->place = 0;
                }
                break;
            }
            break;
        default:
            break;
        }
    }
}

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
extern int F_h00_34E0();
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};

F_h09_26C6(shown, sprite)
struct ShownAnimal *shown;
struct Sprite *sprite;
{
    int x;
    int y;

    switch (shown->place) {
    case 1:
        x = 8;
        y = 80 - shown->anchor_y;
        break;
    case 2:
        x = 14;
        y = 108 - shown->anchor_y;
        break;
    case 3:
        x = 44;
        y = 124 - shown->anchor_y;
        break;
    case 4:
        x = 78 - shown->anchor_x;
        y = 124 - shown->anchor_y;
        break;
    case 5:
        x = 140;
        y = 106 - shown->anchor_y;
        break;
    case 6:
        x = 146;
        y = 64 - shown->anchor_y;
        break;
    case 7:
        x = 144;
        y = 106 - shown->anchor_y;
        break;
    case 8:
        x = 206 - shown->anchor_x;
        y = 106 - shown->anchor_y;
        break;
    case 9:
        x = 271 - shown->anchor_x;
        y = 121 - shown->anchor_y;
        break;
    case 10:
        x = 272;
        y = 70 - shown->anchor_y;
        break;
    case 11:
        x = 232;
        y = 121 - shown->anchor_y;
        break;
    case 12:
        x = 217;
        y = 151 - shown->anchor_y;
        break;
    case 13:
        x = 240;
        y = 36;
        break;
    case 14:
        x = 0;
        y = 176 - shown->anchor_y;
        break;
    default:
        x = 100;
        y = 100;
        break;
    }
    sprite->frame = shown->frame;
    sprite->x = x;
    sprite->y = y;
    F_h00_34E0(sprite);
}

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
extern int F_h00_34E0();
extern struct Sprite G_h01_3ACA;
extern struct Sprite G_h01_3B00;
extern struct Sprite G_h01_3B36;
extern struct Sprite G_h01_3B6C;
extern struct Sprite G_h01_3BA2;
extern struct Sprite G_h01_3BD8;
extern struct Sprite G_h01_3C0E;
extern struct Sprite G_h01_3C44;
extern struct Sprite G_h01_3C7A;
extern struct Sprite G_h01_3CB0;
extern struct Sprite G_h01_3CE6;
extern struct Sprite G_h01_3D1C;
extern struct Sprite G_h01_3D52;

/* The plants before a place cover the animal again. */
F_h09_28A0(place)
char place;
{
    long unused;
    long unused_too;

    switch (place) {
    case 1:
        F_h00_34E0(&G_h01_3ACA);
        break;
    case 2:
        F_h00_34E0(&G_h01_3B00);
        break;
    case 4:
        F_h00_34E0(&G_h01_3B6C);
    case 3:
        F_h00_34E0(&G_h01_3B36);
        break;
    case 5:
        F_h00_34E0(&G_h01_3BA2);
    case 7:
        F_h00_34E0(&G_h01_3C0E);
        break;
    case 6:
        F_h00_34E0(&G_h01_3BD8);
        break;
    case 8:
        F_h00_34E0(&G_h01_3C44);
        F_h00_34E0(&G_h01_3C0E);
        break;
    case 9:
        F_h00_34E0(&G_h01_3C7A);
    case 11:
        F_h00_34E0(&G_h01_3CE6);
        break;
    case 10:
        F_h00_34E0(&G_h01_3CB0);
        break;
    case 12:
        F_h00_34E0(&G_h01_3D1C);
        break;
    case 13:
        F_h00_34E0(&G_h01_3D52);
        break;
    default:
        break;
    }
}

extern char G_h01_46E0;
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define AIM_AHEAD 1
#define AIM_RIGHT 2
struct ShownAnimal {
    unsigned char place;
    char unused;
    unsigned int animal;
    unsigned char frame, step;
    char ticks;
    char unused_too;
    int anchor_x, anchor_y;
};
struct AnimalFacts {
    char places;
    char unused;
    int anchor_x, anchor_y;
};
extern unsigned int G_h01_4262;
extern unsigned int G_h01_4264[6];
extern struct AnimalFacts G_h01_4272[32];
extern struct ShownAnimal G_h01_4332[3];
extern char G_h01_0468[14];
extern char G_h01_7192;
extern unsigned char G_h01_4188;
#define PLACES_OF(animal) *((unsigned char *)G_h01_4272 + (long)(animal - 14) * 6)

/* Nothing comes when the animal chosen does not fit the place chosen. In the easy game an animal waits longer
 * on a side Webby does not aim at. */
F_h09_298E(side)
char side;
{
    unsigned animal;
    int place;
    register struct ShownAnimal *shown;

    for (;;) {
        if ((unsigned)F_h00_463E() % 100 < G_h01_7192)
            animal = G_h01_4262;
        else
            animal = G_h01_4264[(unsigned)F_h00_463E() % 6];
        if (!side) {
            place = (unsigned)F_h00_463E() % 5;
            if (PLACES_OF(animal) & G_h01_0468[place]) {
                if (place == 4)
                    place = 13;
                shown = G_h01_4332;
                shown->place = place + 1;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!G_h01_46E0 && G_h01_4188)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = G_h01_4272[animal - 14].anchor_x;
                shown->anchor_y = G_h01_4272[animal - 14].anchor_y;
                F_h00_57D2(103);
                break;
            }
            break;
        }
        if (side == 1) {
            place = (int)F_h00_463E() & 3;
            if (PLACES_OF(animal) & G_h01_0468[place + 5]) {
                shown = &G_h01_4332[1];
                shown->place = place + 5;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!G_h01_46E0 && G_h01_4188 != AIM_AHEAD)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = G_h01_4272[animal - 14].anchor_x;
                shown->anchor_y = G_h01_4272[animal - 14].anchor_y;
                F_h00_57D2(105);
                break;
            }
            break;
        }
        if (side == 2) {
            place = (unsigned)F_h00_463E() % 5;
            if (PLACES_OF(animal) & G_h01_0468[place + 9]) {
                shown = &G_h01_4332[2];
                shown->place = place + 9;
                shown->animal = animal;
                shown->frame = 0;
                shown->step = 1;
                if (!G_h01_46E0 && G_h01_4188 != AIM_RIGHT)
                    shown->ticks = 2;
                else
                    shown->ticks = 1;
                shown->anchor_x = G_h01_4272[animal - 14].anchor_x;
                shown->anchor_y = G_h01_4272[animal - 14].anchor_y;
                F_h00_57D2(104);
                break;
            }
            break;
        }
    }
}

extern int F_h00_307C();
extern int F_h00_35DC();
extern int F_h00_86A8();
extern int F_h04_27FE();

F_h09_2C22()
{
    F_h00_35DC(8, 8, "OUT OF MEMORY", 15, 0);
    F_h00_307C();
    F_h00_86A8(150L);
    F_h04_27FE("Out of Memory");
}

