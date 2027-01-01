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
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define KEEP_SCREEN_AS_BACKGROUND() \
    F_h00_8A46(G_h01_46D2, 0L, 0L, G_h01_46CE, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
#define WAIT_FOR_SOUND() while (G_h01_2A16 != 0)
extern char G_h01_46E1;
extern long G_h01_46CA;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_5370;
extern char *G_h01_46D6;
extern long G_h01_2C26;
extern char G_h01_2C2C;
extern char G_h01_5E5E;
extern long G_h01_46DA;
extern long G_h01_2A16;
extern char G_h01_1F36;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_3B84();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern int F_h00_09C0();
extern unsigned int F_h00_463E();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_4D04();
extern int F_h00_4EC6();
extern int F_h00_86A8();
extern int F_h00_8A46();
extern int F_h00_8BC8();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
extern long F_h00_86DC();
extern int F_h00_868C();
#define SEGMENTS_A_DAY 42
struct Size {
    int width, height;
};
struct Sprite *F_h05_1860();
extern long G_h01_5484[17];
extern int G_h01_5E42;
extern int G_h01_0A82;
extern int G_h01_0A84;
extern int G_h01_5E4C;
extern int G_h01_5E56;
extern int G_h01_5E5C;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern float G_h01_09B2[32];
extern float G_h01_5DAC[32];
extern int G_h01_5E40;
extern int G_h01_5E3E;
extern int G_h01_5E3C;
extern char G_h01_5E59;
extern char G_h01_0A89;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern int G_h01_5E54;
extern char G_h01_0A88;
extern char G_h01_0A86;
extern char G_h01_0A87;
extern int G_h01_5E44;
extern int G_h01_5E46;
extern int G_h01_5E48;
extern int G_h01_5E4A;
extern char G_h01_5E5A;
extern char G_h01_5E5F;
extern char G_h01_5E61;
extern char G_h01_5E60;
extern char G_h01_5E62;
extern char G_h01_15A6[1];
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_544E;
extern struct Sprite G_h01_5CD4;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_58D2;
extern struct Sprite G_h01_5D0A;
extern struct Sprite G_h01_5B90;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_5C68;
extern struct Sprite G_h01_593E;
extern struct Sprite G_h01_5974;
extern struct Sprite G_h01_59AA;
extern struct Sprite G_h01_5C9E;
extern struct Sprite G_h01_54C8;
extern struct Sprite G_h01_5D76;
extern struct Sprite G_h01_5D40;
extern struct Sprite G_h01_5AEE;
extern struct Sprite G_h01_5534[2];
extern struct Sprite G_h01_57C0[2];
extern struct Sprite G_h01_582C;
extern struct Sprite G_h01_5862;
extern struct Sprite G_h01_55A4;
extern struct Sprite G_h01_55DA;
extern struct Sprite G_h01_5610;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_5754;
extern struct Sprite G_h01_578A;
extern struct Sprite G_h01_5646;
extern struct Sprite G_h01_5BFC;
extern struct Sprite G_h01_5BC6;
extern struct Sprite G_h01_5B24;
extern struct Sprite G_h01_5A4C;
extern struct Sprite G_h01_5A82;
extern struct Sprite G_h01_5AB8;
extern struct Sprite G_h01_59E0;
extern struct Sprite G_h01_5A16;
extern struct Sprite G_h01_589C;
extern struct Sprite G_h01_5908;
#define LOW_BYTE(value) ((char *)&value)[1]
#define DRAW_CAUGHT_LINES() \
    DRAW_LINE(G_h01_5E44, G_h01_5E46, (int)G_h01_5E34 + k, (int)G_h01_5E38 + 20); \
    DRAW_LINE(G_h01_5E48, G_h01_5E4A, (int)G_h01_5E34 + k, (int)G_h01_5E38 + 20)

/* One journey of so many days, alone or in a race with the rival. The result is 1 when the plane reached the
 * shed: 0 after a crash or when the rival was faster. A fast flight saves a day, a slow one costs one. */
recovered(days, has_rival)
int days;
char has_rival;
{
    int key;
    int contact;
    int i;
    int j;
    int k;
    int speed;
    struct Sprite *plane;
    long main_archive;
    char unused;
    int passes;
    int result;
    char day_at_start;
    char extra_days;

    G_h01_1F36 = 0;
    G_h01_5E5E = 0;
    passes = 0;
    G_h01_5E5A = 0;
    extra_days = 0;
    G_h01_5E4C = 0;
    G_h01_0A7E = 0.0;
    G_h01_0A84 = 0;
    G_h01_0A82 = 0;
    G_h01_0A89 = 0;
    G_h01_5E59 = 0;
    G_h01_5E40 = 0;
    G_h01_5E3E = 0;
    G_h01_5E3C = 0;
    G_h01_0A87 = 0;
    G_h01_0A86 = 0;
    G_h01_0A88 = 0;
    contact = 0;
    unused = 0;
    G_h01_5E56 = 0;
    day_at_start = G_h01_46E1;
    G_h01_5E54 = 0;
    G_h01_5E4C = 0;
    G_h01_5E52 = 0;
    G_h01_5E58 = has_rival;
    G_h01_5E42 = days * SEGMENTS_A_DAY;
    main_archive = G_h01_46DA;

    F_h00_0FDE(1);
    G_h01_46DA = F_h00_86DC("DT1:plane.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    F_h05_3B6C();
    F_h00_291E(61, &G_h01_544E);
    F_h00_291E(62, &G_h01_593E);
    F_h00_291E(63, &G_h01_5974);
    F_h00_291E(64, &G_h01_59AA);
    F_h00_291E(65, &G_h01_5CD4);
    F_h00_291E(66, &G_h01_5D0A);
    F_h00_291E(67, &G_h01_5D76);
    G_h01_593E.x = 8;
    G_h01_593E.y = 178;
    G_h01_5974.x = 72;
    G_h01_5974.y = 185;
    F_h00_57D2(NO_SOUND);
    F_h00_4EC6();
    F_h00_0FDE(1);
    F_h00_4D04(5);
    F_h00_0FDE(1);
    F_h00_2816(G_h01_46DA);
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
    F_h00_330E();
    F_h00_8BC8(G_h01_46CA, 7L);
    F_h00_307C();
    G_h01_46D6 = G_h01_15A6;
    F_h00_31AA(G_h01_15A6);
    G_h01_2C26 = 0;
    G_h01_2C2C = 0;
    G_h01_5C68.y = 24;
    G_h01_5C68.x = 0;

    for (i = 0; i < 16; i++) {
        G_h01_5DAC[2 * i] = G_h01_09B2[2 * i] * 0.6;
        G_h01_5DAC[2 * i + 1] = G_h01_09B2[2 * i + 1] * 0.6;
    }
    G_h01_5E34 = 0.0;
    G_h01_5E38 = 139.0;
    F_h00_57D2(9);
    F_h00_435E();

    for (;;) {
        plane = F_h05_1860();
        speed = (int)G_h01_0A7E;
        F_h00_57D2((speed << 11) | 8);
        if (plane == &G_h01_5B5A)
            goto flight_is_over;
        passes = passes + 1;
        G_h01_5E5C = passes;
        if ((unsigned int)passes > (unsigned int)60000)
            passes = 60000;
        F_h05_131C(plane);
        if (G_h01_5E5A != 0 && G_h01_5E5A < 8 && (G_h01_5E5A & 1)) {
            F_h00_35DC(144, 80, "$50", 4, 9);
            G_h01_5E5A = G_h01_5E5A + 1;
            if (G_h01_5E5A >= 16)
                G_h01_5E5A = 0;
        }
        F_h00_307C();
        contact = F_h05_318E();
        key = F_h00_4376();
        if (key & 128) {
            if (G_h01_0A7E < 14)
                G_h01_0A7E = G_h01_0A7E + 0.5;
            else
                G_h01_0A7E = G_h01_0A7E + -0.25;
        } else {
            if (G_h01_0A7E >= 0.01) {
                G_h01_0A7E = G_h01_0A7E + -0.15;
                if (G_h01_0A7E < 0)
                    G_h01_0A7E = 0.0;
            }
        }
        if ((key & 63) == 1)
            G_h01_5E3E = 1;
        else if ((key & 63) == 5)
            G_h01_5E3C = 1;

        if (contact == 0)
            goto no_contact;
        if (contact == 1) {
            G_h01_5E4C = 0;
            F_h05_131C(&G_h01_544E);
            KEEP_SCREEN_AS_BACKGROUND();
            F_h00_307C();
            DRAW_BACKGROUND();
            F_h00_57D2(60);
            F_h05_3AF6();
            F_h05_131C(&G_h01_544E);
            F_h00_307C();
            WAIT_FOR_SOUND();
            goto flight_is_over;
        }
        goto flight_is_over;

    no_contact:
        if (G_h01_0A88 != 0) {
            G_h01_0A7E = 0.5;
            if (G_h01_0A88 == 1)
                j = 8;
            else if (G_h01_0A88 == 2)
                j = 13;
            plane = &G_h01_544E;
            plane->frame = LOW_BYTE(G_h01_5E40);
            for (i = 0; i < j; i++) {
                G_h01_5E38 = G_h01_5E38 + -5;
                plane->y = (int)G_h01_5E38;
                F_h05_131C(plane);
                F_h00_307C();
            }
            G_h01_0A88 = 0;
            continue;
        }
        if (G_h01_0A86 != 0) {
            G_h01_5E40 = 0;
            F_h00_57D2(47);
            for (j = 0; j < 6; j++) {
                G_h01_58D2.x = G_h01_5908.x + 18;
                G_h01_58D2.y = G_h01_5908.y + 22;
                F_h05_131C(&G_h01_58D2);
                F_h00_34E0(&G_h01_589C);
                F_h00_34E0(&G_h01_5908);
                F_h00_34E0(&G_h01_58D2);
                F_h05_2CD4(G_h01_0A84);
                F_h00_307C();
            }
            k = (unsigned int)F_h00_463E() % 20;
            if (k < 6)
                k = 6;
            G_h01_0A82 = G_h01_0A82 - k;
            G_h01_5E4C = 0;
            if (G_h01_0A82 < 0)
                G_h01_0A82 = 0;
            G_h01_0A84 = G_h01_0A82;
            G_h01_5E4C = 0;
            G_h01_589C.x = 0;
            G_h01_5908.x = G_h01_589C.x + 7;
            G_h01_58D2.x = G_h01_5908.x + 18;
            i = -20;
            G_h01_589C.y = i;
            G_h01_5908.y = G_h01_589C.y + G_h01_589C.frame_rows - 11;
            G_h01_58D2.y = G_h01_5908.y + 22;
            F_h05_131C(&G_h01_58D2);
            F_h00_34E0(&G_h01_589C);
            F_h00_34E0(&G_h01_5908);
            F_h00_34E0(&G_h01_58D2);
            F_h05_2CD4(G_h01_0A82);
            G_h01_2C2C = 0;
            G_h01_2C26 = 0;
            F_h00_330E();
            F_h00_307C();
            G_h01_46D6 = G_h01_15A6;
            F_h00_31AA(G_h01_15A6);
            while (i < 50) {
                G_h01_589C.y = i;
                G_h01_5908.y = G_h01_589C.y + G_h01_589C.frame_rows - 11;
                G_h01_58D2.y = G_h01_5908.y + 22;
                F_h05_131C(&G_h01_58D2);
                F_h00_34E0(&G_h01_589C);
                F_h00_34E0(&G_h01_5908);
                F_h00_34E0(&G_h01_58D2);
                F_h05_2CD4(G_h01_0A82);
                F_h00_307C();
                i = i + 6;
            }
            for (j = 0; j <= 5; j++) {
                F_h05_131C(&G_h01_58D2);
                F_h00_34E0(&G_h01_589C);
                if (j < 3)
                    F_h00_34E0(&G_h01_5908);
                F_h00_34E0(&G_h01_58D2);
                F_h05_2CD4(G_h01_0A82);
                F_h00_307C();
            }
            G_h01_5E34 = (float)G_h01_58D2.x;
            G_h01_5E38 = (float)G_h01_58D2.y;
            G_h01_544E.frame = LOW_BYTE(G_h01_5E40);
            G_h01_544E.x = (int)G_h01_5E34;
            G_h01_544E.y = (int)G_h01_5E38;
            while (i > -52) {
                F_h05_131C(&G_h01_544E);
                F_h00_34E0(&G_h01_589C);
                F_h00_34E0(&G_h01_544E);
                F_h05_2CD4(G_h01_0A82);
                F_h00_307C();
                i = i - 6;
                G_h01_589C.y = i;
            }
            if (G_h01_0A7E < 3)
                G_h01_0A7E = 3.0;
            G_h01_0A86 = 0;
            G_h01_0A87 = 0;
            G_h01_5E3C = 0;
            G_h01_5E3E = 0;
            F_h00_435E();
            continue;
        }
        if (G_h01_0A87 == 0)
            continue;
        if (G_h01_5E40 < 5 || G_h01_5E40 > 11) {
            k = 20;
            G_h01_5E40 = 0;
        } else {
            G_h01_5E40 = 8;
            k = 5;
        }
        G_h01_544E.frame = LOW_BYTE(G_h01_5E40);
        *G_h01_5370 = 7;
        F_h00_57D2(44);
        while (G_h01_0A7E > 0) {
            F_h05_131C(&G_h01_544E);
            DRAW_CAUGHT_LINES();
            F_h05_2CD4(G_h01_0A84);
            if (G_h01_0A84 - G_h01_0A82 < 3)
                F_h05_2CD4(G_h01_0A84 + 1);
            F_h00_307C();
            G_h01_5E34 += G_h01_09B2[2 * G_h01_5E40] * G_h01_0A7E;
            G_h01_5E38 -= G_h01_09B2[2 * G_h01_5E40 + 1] * G_h01_0A7E;
            if (G_h01_5E34 >= 288) {
                G_h01_5E34 = 288.0;
                G_h01_0A7E = 1.0;
                break;
            }
            if (G_h01_5E34 <= 0) {
                G_h01_5E34 = 0.0;
                G_h01_0A7E = 1.0;
                break;
            }
            G_h01_544E.x = (int)G_h01_5E34;
            G_h01_544E.y = (int)G_h01_5E38;
            G_h01_0A7E = G_h01_0A7E + -1;
        }
        for (j = 0; j < 3; j++) {
            F_h05_131C(&G_h01_544E);
            DRAW_CAUGHT_LINES();
            F_h05_2CD4(G_h01_0A84);
            if (G_h01_0A84 - G_h01_0A82 < 3)
                F_h05_2CD4(G_h01_0A84 + 1);
            F_h00_307C();
        }
        if (G_h01_5E40 == 0) {
            G_h01_5E40 = 8;
            i = G_h01_5E48 - 20;
            j = (int)G_h01_5E34;
            k = 20;
        } else {
            G_h01_5E40 = 0;
            i = -(G_h01_5E48 + 32);
            j = (int)(-G_h01_5E34);
            k = 5;
        }
        G_h01_544E.frame = LOW_BYTE(G_h01_5E40);
        F_h00_57D2(61);
        while (j > i) {
            F_h05_131C(&G_h01_544E);
            DRAW_CAUGHT_LINES();
            F_h05_2CD4(G_h01_0A84);
            if (G_h01_0A84 - G_h01_0A82 < 3)
                F_h05_2CD4(G_h01_0A84 + 1);
            F_h00_307C();
            G_h01_5E34 += G_h01_09B2[2 * G_h01_5E40] * G_h01_0A7E;
            G_h01_5E38 -= G_h01_09B2[2 * G_h01_5E40 + 1] * G_h01_0A7E;
            if (G_h01_5E34 >= 288) {
                G_h01_5E34 = 288.0;
                break;
            }
            if (G_h01_5E34 <= 0) {
                G_h01_5E34 = 0.0;
                break;
            }
            if (j <= 0)
                j = (int)(-G_h01_5E34);
            else
                j = (int)G_h01_5E34;
            G_h01_544E.x = (int)G_h01_5E34;
            G_h01_544E.y = (int)G_h01_5E38;
            G_h01_0A7E = G_h01_0A7E + 1;
        }
        F_h00_57D2(48);
        G_h01_0A87 = 0;
        G_h01_5E3C = 0;
        G_h01_5E3E = 0;
        F_h00_435E();
        continue;
    }

flight_is_over:
    if (contact == 2) {
        result = 2;
    } else if (plane == &G_h01_5B5A) {
        F_h00_57D2(NO_SOUND);
        G_h01_5B90.x = (int)(G_h01_5E34 + -3);
        G_h01_5B90.y = (int)(G_h01_5E38 + -21);
        F_h00_86A8(5L);
        F_h00_57D2(43);
        for (i = 0; i <= 24; i++) {
            F_h05_131C(&G_h01_5B5A);
            G_h01_5B90.frame = i % 3;
            if (i < 13)
                G_h01_5B5A.frame = i / 3;
            F_h00_34E0(&G_h01_5B5A);
            F_h00_34E0(&G_h01_5B90);
            F_h00_307C();
        }
        result = 0;
    } else {
        result = 1;
    }

land:
    FREE_SPRITE(G_h01_544E);
    for (i = 0; i < 17; i++)
        F_h00_3B84(G_h01_5484[i]);
    for (i = 0; i < 2; i++) {
        FREE_SPRITE(G_h01_5534[i]);
        FREE_SPRITE((&G_h01_567C)[i]);
        FREE_SPRITE((&G_h01_56E8)[i]);
        FREE_SPRITE((&G_h01_54C8)[i]);
        if (G_h01_5E5F != 0)
            FREE_SPRITE(G_h01_57C0[i]);
    }
    FREE_SPRITE(G_h01_5754);
    FREE_SPRITE(G_h01_578A);
    FREE_SPRITE(G_h01_55A4);
    FREE_SPRITE(G_h01_5646);
    FREE_SPRITE(G_h01_55DA);
    FREE_SPRITE(G_h01_5610);
    if (G_h01_5E5F != 0) {
        FREE_SPRITE(G_h01_582C);
        FREE_SPRITE(G_h01_5862);
    }
    if (G_h01_5E60 != 0)
        F_h00_3B84(G_h01_5898);
    if (G_h01_5E61 != 0)
        F_h00_3B84(G_h01_55A0);
    if (G_h01_5E62 != 0) {
        FREE_SPRITE(G_h01_589C);
        FREE_SPRITE(G_h01_58D2);
        FREE_SPRITE(G_h01_5908);
    }
    FREE_SPRITE(G_h01_5974);
    FREE_SPRITE(G_h01_59AA);
    FREE_SPRITE(G_h01_59E0);
    FREE_SPRITE(G_h01_5A16);
    FREE_SPRITE(G_h01_5A4C);
    FREE_SPRITE(G_h01_5A82);
    FREE_SPRITE(G_h01_5AB8);
    FREE_SPRITE(G_h01_5AEE);
    FREE_SPRITE(G_h01_5B24);
    FREE_SPRITE(G_h01_5B5A);
    FREE_SPRITE(G_h01_5B90);
    FREE_SPRITE(G_h01_5BC6);
    FREE_SPRITE(G_h01_5BFC);
    FREE_SPRITE(G_h01_5C32);
    if (G_h01_5E58 != 0) {
        FREE_SPRITE(G_h01_5C68);
        FREE_SPRITE(G_h01_5C9E);
    }
    FREE_SPRITE(G_h01_5D0A);
    FREE_SPRITE(G_h01_5CD4);
    if (result == 1) {
        if ((unsigned int)passes < (unsigned int)(G_h01_5E42 * 5))
            extra_days = -1;
        else if ((unsigned int)passes > (unsigned int)(G_h01_5E42 * 11))
            extra_days = 1;
    }
    G_h01_46E1 = day_at_start;
    G_h01_46E1 = G_h01_46E1 + extra_days + days;
    for (i = 0; i <= 1; i++) {
        F_h00_34E0(&G_h01_593E);
        if (G_h01_46E1 < 10)
            F_h00_09C0(18, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
        else
            F_h00_09C0(14, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
        F_h00_307C();
    }
    FREE_SPRITE(G_h01_593E);
    FREE_SPRITE(G_h01_5D40);
    FREE_SPRITE(G_h01_5D76);
    F_h00_57D2(NO_SOUND);
    F_h00_4EC6();
    F_h00_0FDE(1);
    if (result == 0) {
        i = (unsigned int)F_h00_463E() % 3;
        switch (i) {
        case 0:
            F_h00_4D04(6);
            break;
        case 1:
            F_h00_4D04(19);
            break;
        case 2:
            F_h00_4D04(20);
            break;
        }
        G_h01_2C2C = 0;
        G_h01_2C26 = 0;
        F_h00_330E();
        F_h00_57D2(119);
        F_h00_86A8(50L);
        WAIT_FOR_SOUND();
        F_h00_4EC6();
    }
    G_h01_2C2C = 0;
    G_h01_2C26 = 0;
    F_h00_0FDE(1);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
    if (result == 2)
        result = 0;
    G_h01_1F36 = 1;
    return result;
}
