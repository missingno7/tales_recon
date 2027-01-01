#define NO_SOUND 0
#define SCENE_CHANGE_SOUND 33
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
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
#define WAIT_FOR_SOUND() while (G_h01_2A16 != 0)
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46DA;
extern long G_h01_2A16;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_330E();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_57D2();
extern int F_h00_4EC6();
extern int F_h00_8BC8();
extern long F_h00_86DC();
extern int F_h00_868C();
extern struct Sprite G_h01_2F1E;
extern struct Sprite G_h01_2F54;
extern struct Sprite G_h01_2F8A;
extern struct Sprite G_h01_2FC0;
extern struct Sprite G_h01_2FF6;
extern struct Sprite G_h01_302C;
extern struct Sprite G_h01_3062;
extern struct Sprite G_h01_3098;
extern struct Sprite G_h01_30CE[5];
extern struct Sprite G_h01_31DC;
extern int G_h01_3212;
extern int G_h01_3216;
extern int G_h01_3214;
extern int G_h01_3218;
extern int G_h01_321A;
extern int G_h01_321E;
extern int G_h01_321C;
extern int G_h01_3220;
extern int G_h01_3222;
extern int G_h01_3226;
extern int G_h01_3224;
extern int G_h01_3228;

/* Loads the scene, shows it and waits up to 200 frames for the player. */
recovered()
{
    int unused;
    long main_archive;
    int unused2;

    F_h00_57D2(SCENE_CHANGE_SOUND);
    WAIT_FOR_SOUND();
    F_h00_4EC6();
    F_h00_330E();
    F_h00_8BC8(G_h01_46CA, 0L);
    main_archive = G_h01_46DA;
    F_h00_0FDE(2);
    G_h01_46DA = F_h00_86DC("DT2:mac.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    F_h00_291E(0, &G_h01_2F1E);
    F_h00_291E(1, &G_h01_2F54);
    F_h00_291E(2, &G_h01_2F8A);
    F_h00_291E(3, &G_h01_2FC0);
    F_h00_291E(4, &G_h01_2FF6);
    F_h00_291E(5, G_h01_46CE);
    F_h00_291E(6, &G_h01_302C);
    F_h00_291E(7, &G_h01_3062);
    F_h00_291E(8, &G_h01_3098);
    F_h00_291E(9, &G_h01_30CE[0]);
    F_h00_291E(10, &G_h01_30CE[1]);
    F_h00_291E(11, &G_h01_30CE[2]);
    F_h00_291E(12, &G_h01_30CE[3]);
    F_h00_291E(13, &G_h01_30CE[4]);
    F_h00_291E(14, &G_h01_31DC);
    F_h00_57D2(NO_SOUND);
    F_h00_435E();
    G_h01_2F1E.x = 40;
    G_h01_2F1E.y = 79;
    G_h01_2F54.x = 40;
    G_h01_2F54.y = 98;
    G_h01_2F8A.x = 40;
    G_h01_2F8A.y = 116;
    G_h01_2FC0.x = 48;
    G_h01_2FC0.y = 79;
    G_h01_2FF6.x = 40;
    G_h01_2FF6.y = 98;
    G_h01_3212 = 0;
    G_h01_3216 = 79;
    G_h01_3214 = 212;
    G_h01_3218 = 79;
    G_h01_321A = 8;
    G_h01_321E = 44;
    G_h01_321C = 208;
    G_h01_3220 = 116;
    G_h01_3222 = 0;
    G_h01_3226 = 62;
    G_h01_3224 = 208;
    G_h01_3228 = 97;
    G_h01_3062.x = 2;
    G_h01_3062.y = 200 - G_h01_3062.frame_rows + 1;
    G_h01_3098.x = 238;
    G_h01_3098.y = 200 - G_h01_3098.frame_rows + 3;
    F_h06_063A();
    F_h00_435E();
    F_h00_134C(40);
    FREE_SPRITE(G_h01_30CE[0]);
    FREE_SPRITE(G_h01_30CE[1]);
    FREE_SPRITE(G_h01_30CE[2]);
    FREE_SPRITE(G_h01_30CE[3]);
    FREE_SPRITE(G_h01_30CE[4]);
    FREE_SPRITE(G_h01_31DC);
    F_h00_868C(G_h01_46DA);
    F_h00_0FDE(1);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
}

extern int F_h00_307C();
extern int F_h00_35DC();
extern int F_h00_86A8();

/* Writes both totals from the last digit on, a digit each ten frames. */
F_h06_028C(rival_x, player_x, rival_total, player_total, pen, background)
int rival_x;
int player_x;
long rival_total;
long player_total;
char pen;
char background;
{
    char rival_digits[11];
    char player_digits[11];
    int rival_first;
    int player_first;
    int rival_right;
    int player_right;

    rival_right = rival_x;
    player_right = player_x;
    rival_digits[10] = 0;
    player_digits[10] = 0;
    rival_first = 10;
    player_first = 10;

    do {
        if (rival_total > 0L || rival_first == 10) {
            rival_digits[--rival_first] = (rival_total % 10L) + '0';
            rival_x = rival_right - ((10 - rival_first) << 3);
        }
        if (player_total > 0L || player_first == 10) {
            player_digits[--player_first] = (player_total % 10L) + '0';
            player_x = player_right - ((10 - player_first) << 3);
        }
        F_h00_35DC(rival_x, 191, &rival_digits[rival_first], pen, background);
        F_h00_35DC(player_x, 179, &player_digits[player_first], pen, background);
        F_h00_307C();
        F_h00_86A8(10L);
        rival_total = rival_total / 10L;
        player_total = player_total / 10L;
    } while (rival_total > 0L || player_total > 0L);

    F_h00_35DC(rival_x, 191, &rival_digits[rival_first], pen, background);
    F_h00_35DC(player_x, 179, &player_digits[player_first], pen, background);
    F_h00_307C();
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
#define NO_GOLD -1
extern struct Sprite G_h01_302C;
extern struct Sprite G_h01_3062;
extern struct Sprite G_h01_3098;
extern struct Sprite G_h01_30CE[5];
extern int G_h01_322A;
extern int G_h01_322C;
extern int G_h01_322E;
extern int G_h01_3230;

/* Draws the beam and both pans with the gold on them, piles 0 to last_pile. */
F_h06_042A(left_x, left_y, right_x, right_y, beam, portrait_frame, rival_last_pile, player_last_pile)
int left_x, left_y, right_x, right_y;
long beam;
char portrait_frame;
int rival_last_pile, player_last_pile;
{
    int i;
    int unused;
    struct Sprite *rival_pile;
    struct Sprite *player_pile;
    int to_pixels;

    to_pixels = 3;
    rival_pile = G_h01_30CE;
    player_pile = G_h01_30CE;
    F_h00_34E0(beam);
    G_h01_302C.x = left_x;
    G_h01_302C.y = left_y;
    for (i = 0; i <= rival_last_pile; i++) {
        rival_pile->x = ((112 - (rival_pile->frame_bytes_per_row << to_pixels)) >> 1) + G_h01_302C.x;
        rival_pile->y = G_h01_302C.y - rival_pile->frame_rows;
        if (i == 0)
            rival_pile->x = rival_pile->x + 8;
        else if (i == 1)
            rival_pile->y = rival_pile->y - 14;
        else if (i == 3) {
            rival_pile->x = rival_pile->x - 8;
            rival_pile->y = rival_pile->y - 13;
        } else if (i == 4)
            rival_pile->y = rival_pile->y - 27;
        F_h00_34E0(rival_pile);
        G_h01_322A = rival_pile->x;
        G_h01_322C = rival_pile->y;
        rival_pile++;
    }
    if (rival_last_pile > NO_GOLD)
        rival_pile--;
    F_h00_34E0(&G_h01_302C);
    G_h01_302C.x = right_x;
    G_h01_302C.y = right_y;
    for (i = 0; i <= player_last_pile; i++) {
        player_pile->x = ((112 - (player_pile->frame_bytes_per_row << to_pixels)) >> 1) + G_h01_302C.x;
        player_pile->y = G_h01_302C.y - player_pile->frame_rows;
        if (i == 0)
            player_pile->x = player_pile->x + 8;
        else if (i == 1)
            player_pile->y = player_pile->y - 14;
        else if (i == 3) {
            player_pile->x = player_pile->x - 8;
            player_pile->y = player_pile->y - 13;
        } else if (i == 4)
            player_pile->y = player_pile->y - 27;
        F_h00_34E0(player_pile);
        G_h01_322E = player_pile->x;
        G_h01_3230 = player_pile->y;
        player_pile++;
    }
    F_h00_34E0(&G_h01_302C);
    G_h01_3062.frame = portrait_frame;
    G_h01_3098.frame = portrait_frame;
}

#define FIRE 0x80
#define BUTTON_SOUND 36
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
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define KEEP_SCREEN_AS_BACKGROUND() \
    F_h00_8A46(G_h01_46D2, 0L, 0L, G_h01_46CE, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern long G_h01_46EE;
extern long G_h01_46F2;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_46D6;
extern int F_h00_0FDE();
extern int F_h00_3AE4();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern unsigned int F_h00_463E();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern int F_h00_8A46();
#define DOLLARS_A_PILE 10000L
#define NO_GOLD -1
#define RIGHT_DOWN 0
#define LEANING_RIGHT 1
#define LEVEL 2
#define LEANING_LEFT 3
#define LEFT_DOWN 4
extern struct Sprite G_h01_2F1E;
extern struct Sprite G_h01_2F54;
extern struct Sprite G_h01_2F8A;
extern struct Sprite G_h01_2FC0;
extern struct Sprite G_h01_2FF6;
extern struct Sprite G_h01_302C;
extern struct Sprite G_h01_3062;
extern struct Sprite G_h01_3098;
extern struct Sprite G_h01_30CE[5];
extern struct Sprite G_h01_31DC;
extern int G_h01_3212;
extern int G_h01_3216;
extern int G_h01_3214;
extern int G_h01_3218;
extern int G_h01_321A;
extern int G_h01_321E;
extern int G_h01_321C;
extern int G_h01_3220;
extern int G_h01_3222;
extern int G_h01_3226;
extern int G_h01_3224;
extern int G_h01_3228;
extern int G_h01_322A;
extern int G_h01_322C;
extern int G_h01_322E;
extern int G_h01_3230;

/* The scales swing until they show who is richer, the totals appear, a voice says who won, and the
 * gold sparkles until the player presses fire.
 */
F_h06_063A()
{
    extern char G_h01_1566;
    struct Sprite *rival_pile;
    struct Sprite *player_pile;
    int sparkle_x;
    int sparkle_y;
    int sparkle_frame;
    int sparkle_side;                   /* 1 the rival's gold, 2 the player's */
    int player_last_pile;
    int rival_last_pile;
    int beam;
    int final_beam;
    int difference;
    int i;
    int step;
    int is_not_held;
    int swing_is_wide;
    int last_beam;
    int first_beam;
    int swings;
    int all_swings;
    int is_dark;
    int to_pixels;

    is_dark = 1;
    to_pixels = 3;
    sparkle_frame = 0;
    sparkle_side = 0;
    step = 1;
    first_beam = RIGHT_DOWN;
    last_beam = LEFT_DOWN;
    is_not_held = 1;
    swing_is_wide = 1;
    rival_last_pile = (G_h01_46F2 / DOLLARS_A_PILE > 4L) ? 4 : G_h01_46F2 / DOLLARS_A_PILE;
    player_last_pile = (G_h01_46EE / DOLLARS_A_PILE > 4L) ? 4 : G_h01_46EE / DOLLARS_A_PILE;
    if (G_h01_46F2 == 0L)
        rival_last_pile = NO_GOLD;
    if (G_h01_46EE == 0L)
        player_last_pile = NO_GOLD;
    difference = rival_last_pile - player_last_pile;
    if (difference < -2)
        final_beam = RIGHT_DOWN;
    else if (difference < 0)
        final_beam = LEANING_RIGHT;
    else if (difference == 0)
        final_beam = LEVEL;
    else if (difference < 3)
        final_beam = LEANING_LEFT;
    else
        final_beam = LEFT_DOWN;
    beam = LEVEL;
    swings = final_beam + 14;
    all_swings = swings;
    if (rival_last_pile == NO_GOLD && player_last_pile == NO_GOLD)
        swings = 0;
    i = 0;
    for (; i <= swings; i++) {
        DRAW_BACKGROUND();
        switch (beam) {
        case RIGHT_DOWN:
            F_h06_042A(G_h01_321A, G_h01_321E, G_h01_321C, G_h01_3220, &G_h01_2F1E, 1, rival_last_pile, player_last_pile);
            break;
        case LEANING_RIGHT:
            F_h06_042A(G_h01_3222, G_h01_3226, G_h01_3224, G_h01_3228, &G_h01_2F54, 1, rival_last_pile, player_last_pile);
            break;
        case LEVEL:
            F_h06_042A(G_h01_3212, G_h01_3216, G_h01_3214, G_h01_3218, &G_h01_2F8A, 2, rival_last_pile, player_last_pile);
            break;
        case LEANING_LEFT:
            F_h06_042A(G_h01_3222, G_h01_3228, G_h01_3224, G_h01_3226, &G_h01_2FF6, 3, rival_last_pile, player_last_pile);
            break;
        case LEFT_DOWN:
            F_h06_042A(G_h01_321A, G_h01_3220, G_h01_321C, G_h01_321E, &G_h01_2FC0, 3, rival_last_pile, player_last_pile);
            break;
        default:
            break;
        }
        F_h00_34E0(&G_h01_3062);
        F_h00_34E0(&G_h01_3098);
        F_h00_35DC(106, 179, "$$$$$$$$$$", 1, 4);
        F_h00_35DC(106, 191, "$$$$$$$$$$", 1, 4);
        if (is_dark) {
            F_h00_307C();
            G_h01_46D6 = (char *)&G_h01_1566;
            F_h00_31AA(&G_h01_1566);
            is_dark = 0;
        } else {
            F_h00_307C();
        }
        if (i < swings) {
            if (i > all_swings / 3 && final_beam > RIGHT_DOWN && final_beam < LEFT_DOWN && beam > RIGHT_DOWN && beam < LEFT_DOWN && swing_is_wide) {
                swing_is_wide = 0;
                last_beam = LEANING_LEFT;
                first_beam = LEANING_RIGHT;
            }
            beam = beam + step;
            if (beam > last_beam) {
                beam = last_beam - 1;
                step = -1;
                F_h00_57D2(67);
            } else if (beam < first_beam) {
                beam = first_beam + 1;
                step = 1;
                F_h00_57D2(68);
            }
        } else if (i == swings && is_not_held) {
            i = swings - 1;
            is_not_held = 0;
        }
        if (i > all_swings / 3 && i <= 2 * (all_swings / 3))
            ;
        else
            (i > 2 * (all_swings / 3));
    }
    F_h00_35DC(106, 179, "          ", 1, 12);
    F_h00_35DC(106, 191, "          ", 1, 12);
    F_h00_307C();
    F_h00_35DC(106, 179, "          ", 1, 12);
    F_h00_35DC(106, 191, "          ", 1, 12);
    F_h00_307C();
    F_h06_028C(186, 186, G_h01_46F2, G_h01_46EE, 1, 0);
    G_h01_3098.frame = beam;
    G_h01_3062.frame = beam;
    F_h00_34E0(&G_h01_3098);
    F_h00_34E0(&G_h01_3062);
    F_h00_307C();
    if (G_h01_3062.frame == 4) {
        i = 0;
        do {
            G_h01_3062.frame = 4;
            G_h01_3098.frame = 5;
            F_h00_34E0(&G_h01_3098);
            F_h00_34E0(&G_h01_3062);
            F_h00_307C();
            G_h01_3062.frame = 5;
            G_h01_3098.frame = 5;
            F_h00_34E0(&G_h01_3098);
            F_h00_34E0(&G_h01_3062);
            F_h00_307C();
            i++;
        } while (i < 7);
    }
    KEEP_SCREEN_AS_BACKGROUND();
    F_h00_307C();
    F_h00_435E();
    FREE_SPRITE(G_h01_2F1E);
    FREE_SPRITE(G_h01_2F54);
    FREE_SPRITE(G_h01_2F8A);
    FREE_SPRITE(G_h01_2FC0);
    FREE_SPRITE(G_h01_2FF6);
    FREE_SPRITE(G_h01_302C);
    FREE_SPRITE(G_h01_3062);
    FREE_SPRITE(G_h01_3098);
    F_h00_4EC6();
    F_h00_0FDE(2);
    i = F_h00_463E() % 5;
    if (G_h01_46EE > G_h01_46F2) {
        switch (i) {
        case 0:
        case 1:
            F_h00_4D04(26);
            break;
        case 2:
        case 3:
            F_h00_4D04(31);
            break;
        case 4:
        case 5:
            F_h00_4D04(32);
            break;
        }
    } else {
        switch (i) {
        case 0:
            F_h00_4D04(29);
            break;
        case 1:
            F_h00_4D04(33);
            break;
        case 2:
            F_h00_4D04(35);
            break;
        case 3:
            F_h00_4D04(36);
            break;
        case 4:
            F_h00_4D04(37);
            break;
        case 5:
            F_h00_4D04(38);
            break;
        }
    }
    F_h00_57D2(119);
    F_h00_86A8(300L);
    F_h00_4EC6();
    rival_pile = &G_h01_30CE[rival_last_pile];
    player_pile = &G_h01_30CE[player_last_pile];
    for (;;) {
        if (F_h00_4376() & FIRE) {
            F_h00_57D2(BUTTON_SOUND);
            break;
        }
        if (sparkle_frame > 4) {
            sparkle_side = 0;
            sparkle_frame = 0;
        }
        if (F_h00_463E() % 100 > 50 || sparkle_frame != 0) {
            if (sparkle_frame == 0) {
                DRAW_BACKGROUND();
                F_h00_307C();
                DRAW_BACKGROUND();
                F_h00_307C();
                if ((F_h00_463E() & 1) && rival_last_pile >= 0) {
                    sparkle_side = 1;
                    sparkle_y = rival_pile->frame_rows;
                    sparkle_x = rival_pile->frame_bytes_per_row << to_pixels;
                    sparkle_y = F_h00_463E() % sparkle_y;
                    if (sparkle_y < (rival_pile->frame_rows >> 1)) {
                        sparkle_x = (rival_pile->frame_bytes_per_row << to_pixels) >> 1;
                        sparkle_x = sparkle_x - 5;
                    } else {
                        sparkle_x = F_h00_463E() % sparkle_x;
                    }
                    if (sparkle_x < 14)
                        sparkle_x = 14;
                    else if (sparkle_x > (rival_pile->frame_bytes_per_row << to_pixels) - 16)
                        sparkle_x = (rival_pile->frame_bytes_per_row << to_pixels) - 16;
                } else if (player_last_pile >= 0) {
                    sparkle_side = 2;
                    sparkle_y = player_pile->frame_rows;
                    sparkle_x = player_pile->frame_bytes_per_row << 3;
                    sparkle_y = F_h00_463E() % sparkle_y;
                    if (sparkle_y < (player_pile->frame_rows >> 1)) {
                        sparkle_x = (player_pile->frame_bytes_per_row << to_pixels) >> 1;
                        sparkle_x = sparkle_x - 5;
                    } else {
                        sparkle_x = F_h00_463E() % sparkle_x;
                    }
                    if (sparkle_x < 14)
                        sparkle_x = 14;
                    else if (sparkle_x > (player_pile->frame_bytes_per_row << to_pixels) - 16)
                        sparkle_x = (player_pile->frame_bytes_per_row << to_pixels) - 16;
                }
            }
            if (sparkle_side == 1 && rival_last_pile >= 0) {
                G_h01_31DC.x = G_h01_322A + sparkle_x;
                G_h01_31DC.y = G_h01_322C + sparkle_y;
                G_h01_31DC.frame = sparkle_frame++;
                if (G_h01_31DC.x < 0)
                    G_h01_31DC.x = 0;
                F_h00_8A46(G_h01_46CE, (long)(unsigned int)(G_h01_31DC.x & 0xfff8), (long)G_h01_31DC.y, G_h01_46D2,
                           (long)(unsigned int)(G_h01_31DC.x & 0xfff8), (long)G_h01_31DC.y, 32L, 18L, 192L, 255L, 0L);
                F_h00_34E0(&G_h01_31DC);
            } else if (sparkle_side == 2 && player_last_pile >= 0) {
                G_h01_31DC.x = G_h01_322E + sparkle_x;
                G_h01_31DC.y = G_h01_3230 + sparkle_y;
                G_h01_31DC.frame = sparkle_frame++;
                if (G_h01_31DC.x < 0)
                    G_h01_31DC.x = 0;
                F_h00_8A46(G_h01_46CE, (long)(unsigned int)(G_h01_31DC.x & 0xfff8), (long)G_h01_31DC.y, G_h01_46D2,
                           (long)(unsigned int)(G_h01_31DC.x & 0xfff8), (long)G_h01_31DC.y, 32L, 18L, 192L, 255L, 0L);
                F_h00_34E0(&G_h01_31DC);
            }
            F_h00_307C();
            F_h00_86A8(5L);
        } else {
            DRAW_BACKGROUND();
            F_h00_307C();
            F_h00_86A8(50L);
        }
    }
    F_h00_435E();
}

