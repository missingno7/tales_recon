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
extern long G_h01_46CA;
extern long G_h01_46D2;
extern int F_h00_34E0();
extern int F_h00_8A46();
extern int F_h00_8BC8();
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define ROCKET 32
#define MOUNTAIN 35
#define OTHER_MOUNTAIN 36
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
extern long G_h01_5484[17];
extern int G_h01_5E42;
extern int G_h01_0A82;
extern int G_h01_0A84;
extern int G_h01_5E4C;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern int G_h01_5E40;
extern char G_h01_5E59;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern int G_h01_5E54;
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_5CD4;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_58D2;
extern struct Sprite G_h01_5D0A;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_5C68;
extern struct Sprite G_h01_5D76;

/* Draws the ground and everything over it, and moves what moves by itself: the rival and the objects. */
F_h05_131C(plane)
struct Sprite *plane;
{
    int i;
    int found_plane;
    int segment_x;
    int end_x;
    int skipped;
    int screen_x;
    int width;
    int segment;
    int unused;
    struct FlightObject *object;
    long ground_bitmap;
    struct Segment *entry;

    found_plane = 0;
    F_h00_8BC8(G_h01_46CA, 9L);
    F_h05_3836();
    segment_x = -G_h01_5E4C;
    if (G_h01_5E4C >= 0) {
        i = G_h01_0A82;
    } else {
        segment_x -= 80;
        i = G_h01_0A82 - 1;
    }
    segment = i;
    entry = &G_h01_5E64[i];
    while (segment_x < 320) {
        ground_bitmap = G_h01_5484[entry->ground];
        skipped = 0;
        segment_x &= -8;
        screen_x = segment_x;
        width = 80;
        if (segment_x < 0) {
            width = segment_x + 80;
            skipped = -segment_x;
            screen_x = 0;
        } else if (segment_x > 240) {
            width = 320 - segment_x;
        }
        if (width > 0) {
            if (entry->ground >= 1 && entry->ground <= 10)
                F_h00_8A46(ground_bitmap, (long)skipped, 0L, G_h01_46D2, (long)screen_x, 144L,
                          (long)width, 32L, 192L, 255L, 0L);
            else
                F_h00_8A46(ground_bitmap, (long)skipped, 0L, G_h01_46D2, (long)screen_x, 160L,
                          (long)width, 16L, 192L, 255L, 0L);
        }
        if (entry->first_object != -1) {
            object = &G_h01_606C[entry->first_object];
            while (object->segment == i) {
                object->x = segment_x;
                switch (object->type) {
                case MOUNTAIN:
                case OTHER_MOUNTAIN:
                    if (width > 0)
                        F_h00_8A46(G_h01_55A0, (long)skipped, 0L, G_h01_46D2,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case RADIO_TOWER:
                    if (width > 0)
                        F_h00_8A46(G_h01_5898, (long)skipped, 0L, G_h01_46D2,
                                  (long)screen_x, (long)object->y, (long)width, (long)object->height, 192L,
                                  255L, 0L);
                    break;
                case ROCKET:
                    object->x = object->x + 32;
                    break;
                case SHED_AT_END:
                    object->x = object->x + 40;
                    break;
                default:
                    break;
                }
                object++;
            }
        }
        if (G_h01_5E58) {
            if (G_h01_5E52 == i) {
                if (i >= G_h01_5E42 - 3 && G_h01_5C68.y < 149)
                    G_h01_5C68.y += 5;
                G_h01_5C68.x = G_h01_5E54 + segment_x;
                F_h00_34E0(&G_h01_5C68);
            }
            G_h01_5E54 += 2;
            if (G_h01_5E54 > 79) {
                G_h01_5E54 = 0;
                G_h01_5E52++;
            }
        }
        if (G_h01_5E42 - 2 == i)
            end_x = segment_x;
        segment_x += 80;
        if (G_h01_5E34 < (float)segment_x) {
            if (found_plane == 0) {
                found_plane = 1;
                G_h01_0A84 = i;
            }
        }
        i++;
        entry++;
    }
    while (segment < i) {
        F_h05_1EFC(segment);
        if (segment == G_h01_0A84) {
            if (G_h01_5E40 == 0) {
                if (plane != &G_h01_5B5A && plane != &G_h01_58D2 &&
                    plane != &G_h01_5C32) {
                    G_h01_5CD4.x = (int)G_h01_5E34;
                    G_h01_5CD4.y = (int)(G_h01_5E38 + 9);
                    G_h01_5CD4.frame = G_h01_5E59;
                    F_h00_34E0(&G_h01_5CD4);
                    if (G_h01_0A7E > 3 && G_h01_0A7E < 7) {
                        G_h01_5D0A.frame = G_h01_5E59;
                        G_h01_5D0A.x = (int)(G_h01_5E34 + -30);
                        G_h01_5D0A.y = (int)(G_h01_5E38 + 12);
                        F_h00_34E0(&G_h01_5D0A);
                    }
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else {
                    F_h00_34E0(plane);
                }
            } else {
                F_h00_34E0(plane);
                if (G_h01_5E40 == 1) {
                    G_h01_5D0A.frame = G_h01_5E59;
                    G_h01_5D0A.x = (int)(G_h01_5E34 + -28);
                    G_h01_5D0A.y = (int)(G_h01_5E38 + 18);
                    F_h00_34E0(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                } else if (G_h01_5E40 == 2) {
                    G_h01_5D0A.frame = G_h01_5E59;
                    G_h01_5D0A.x = (int)(G_h01_5E34 + -28);
                    G_h01_5D0A.y = (int)(G_h01_5E38 + 22);
                    F_h00_34E0(&G_h01_5D0A);
                    G_h01_5E59++;
                    if (G_h01_5E59 > 3)
                        G_h01_5E59 = 0;
                }
            }
        }
        F_h05_2CD4(segment);
        if (G_h01_5E42 - 2 == segment++) {
            G_h01_5D76.x = end_x + 40;
            G_h01_5D76.y = 149;
            F_h00_34E0(&G_h01_5D76);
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
extern int F_h00_307C();
extern int F_h00_57D2();
#define WATER 12
struct Segment {
    int ground;
    int first_object;
};
extern struct Segment G_h01_5E64[130];
extern int G_h01_5E42;
extern int G_h01_0A82;
extern int G_h01_0A84;
extern int G_h01_5E4C;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern float G_h01_09B2[32];
extern float G_h01_5DAC[32];
extern int G_h01_5E40;
extern int G_h01_5E3E;
extern int G_h01_5E3C;
extern char G_h01_0A89;
extern int G_h01_2F10;
extern int G_h01_2F12;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern char G_h01_0A3A[16];
extern char G_h01_0A4A[16];
extern char G_h01_0A5A[16];
extern char G_h01_0A6A[16];
extern struct Sprite G_h01_544E;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_5C32;
#define LOW_BYTE(value) ((char *)&value)[1]

/* Moves the plane by its speed and heading; climbing costs speed and diving gives it. Returns the sprite to
 * draw: the plane, or the wreck after the second hard landing. */
struct Sprite *F_h05_1860()
{
    struct Sprite *plane;
    int lowest_y;
    float old_x;
    float moved;
    int i;
    int flies_right;

    old_x = G_h01_5E34;
    if (G_h01_0A7E != 0) {
        G_h01_5E34 += G_h01_09B2[G_h01_5E40 * 2] * G_h01_0A7E;
        G_h01_5E38 -= G_h01_09B2[G_h01_5E40 * 2 + 1] * G_h01_0A7E;
    }
    if (G_h01_5E40 > 8 && G_h01_5E40 < 16) {
        G_h01_5E34 += G_h01_5DAC[G_h01_5E40 * 2];
        G_h01_5E38 -= G_h01_5DAC[G_h01_5E40 * 2 + 1];
        if (G_h01_5E40 == 12)
            G_h01_0A7E = G_h01_0A7E + 0.6;
        else
            G_h01_0A7E = G_h01_0A7E + 0.4;
    }
    if (G_h01_5E40 > 0 && G_h01_5E40 < 8) {
        G_h01_5E34 -= G_h01_5DAC[G_h01_5E40 * 2];
        G_h01_5E38 += G_h01_5DAC[G_h01_5E40 * 2 + 1];
        if (G_h01_5E40 == 4)
            G_h01_0A7E = G_h01_0A7E + -0.4;
        else
            G_h01_0A7E = G_h01_0A7E + -0.17;
    }
    if (G_h01_5E40 >= 4 && G_h01_5E40 <= 12) {
        if (G_h01_5E3C > 0 && G_h01_0A7E > 0) {
            G_h01_5E40++;
            if (G_h01_5E40 > 15)
                G_h01_5E40 = 0;
        } else if (G_h01_5E3E > 0 && G_h01_0A7E > 2) {
            G_h01_5E40--;
            if (G_h01_5E40 < 0)
                G_h01_5E40 += 16;
        }
    } else {
        if (G_h01_5E3C > 0 && G_h01_0A7E > 2) {
            G_h01_5E40++;
            if (G_h01_5E40 > 15)
                G_h01_5E40 = 0;
        } else if (G_h01_5E3E > 0 && G_h01_0A7E > 0) {
            G_h01_5E40--;
            if (G_h01_5E40 < 0)
                G_h01_5E40 += 16;
        }
    }

    if (G_h01_0A84 < 2 || G_h01_0A84 > G_h01_5E42 - 2)
        lowest_y = 139;
    else
        lowest_y = 144;
    moved = G_h01_5E34 - old_x;
    G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
    if (G_h01_5E40 > 4 && G_h01_5E40 < 12)
        flies_right = 0;
    else
        flies_right = 1;

    if (G_h01_5E34 > 90 && flies_right != 0 && G_h01_0A84 < G_h01_5E42 - 2) {
        G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
        G_h01_5E34 = 90.0;
    } else if (G_h01_5E34 < 80 && flies_right == 0 && G_h01_0A82 != 0) {
        G_h01_5E4C = (int)((float)G_h01_5E4C + moved);
        G_h01_5E34 = 80.0;
    } else if (G_h01_0A84 == G_h01_5E42 && G_h01_5E34 > 288 &&
               G_h01_0A82 + 3 == G_h01_5E42) {
        G_h01_5E4C = 0;
        G_h01_5E34 = 288.0;
        G_h01_5E40 = 8;
    } else if (G_h01_0A84 == 0 && flies_right == 0 && G_h01_5E34 < 0.0) {
        G_h01_5E34 = 0.0;
        G_h01_5E40 = 0;
        G_h01_5E4C = 0;
    }

    if (G_h01_5E4C > 79) {
        if (G_h01_0A82 + 3 < G_h01_5E42)
            G_h01_0A82++;
        G_h01_5E4C -= 80;
    } else if (G_h01_5E4C < -79) {
        G_h01_5E4C += 80;
        if (G_h01_0A82 > 0)
            G_h01_0A82--;
    }

    if ((G_h01_0A82 + 3 >= G_h01_5E42 && G_h01_5E34 > 80) ||
        (G_h01_0A82 == 0 && G_h01_0A84 < 2 && flies_right == 0))
        G_h01_5E4C = 0;

    if (G_h01_0A7E < 3 && G_h01_5E38 < (float)lowest_y)
        G_h01_5E40 = F_h05_3A9E(G_h01_5E40);
    if (G_h01_5E38 < 0.0) {
        G_h01_5E40 = F_h05_3A9E(G_h01_5E40);
        G_h01_5E38 = 0.0;
    } else if (G_h01_5E38 > (float)lowest_y) {
        if (G_h01_0A84 >= G_h01_5E42 - 1 &&
            (G_h01_5E40 > 12 || G_h01_5E40 == 0)) {
            G_h01_5E40 = 0;
            G_h01_5E38 = (float)lowest_y;
        } else if (G_h01_0A89 > 1) {
            G_h01_0A7E = 0.0;
            G_h01_5E40 = 0;
            G_h01_5E38 = (float)lowest_y;
            plane = &G_h01_5B5A;
            plane->frame = 0;
            plane->x = (int)(G_h01_5E34 + 8);
            plane->y = (int)(G_h01_5E38 + -14);
            if (G_h01_5E64[G_h01_0A84].ground == WATER) {
                F_h00_57D2(58);
                G_h01_5C32.x = (int)(G_h01_5E34 + -24);
                G_h01_5C32.y = 176 - G_h01_5C32.frame_rows - 8;
                for (i = 1; i < 4; i++) {
                    F_h05_131C(&G_h01_5C32);
                    F_h00_307C();
                }
                return plane;
            } else {
                F_h00_57D2(43);
                return plane;
            }
        } else {
            G_h01_0A89++;
            G_h01_5E38 = (float)(lowest_y - 4);
            if (G_h01_5E40 > 11) {
                G_h01_5E40 = 1;
                if (G_h01_0A7E < 4)
                    G_h01_0A7E = 4.0;
            } else if (G_h01_5E40 > 7) {
                G_h01_5E40 = 7;
                if (G_h01_0A7E < 4)
                    G_h01_0A7E = 4.0;
            } else {
                G_h01_5E40 = 5;
                G_h01_0A7E = 5.0;
            }
            F_h00_57D2(66);
        }
    }

    plane = &G_h01_544E;
    plane->frame = LOW_BYTE(G_h01_5E40);
    plane->x = (int)G_h01_5E34;
    plane->y = (int)G_h01_5E38;
    G_h01_2F10 = (int)((float)G_h01_0A4A[G_h01_5E40] + G_h01_5E38);
    G_h01_2F12 =
        (int)((float)G_h01_0A6A[G_h01_5E40] + G_h01_5E38);
    G_h01_2F14 = (int)((float)G_h01_0A3A[G_h01_5E40] + G_h01_5E34);
    G_h01_2F16 =
        (int)((float)G_h01_0A5A[G_h01_5E40] + G_h01_5E34);
    G_h01_5E3E = 0;
    G_h01_5E3C = 0;
    return plane;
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
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define BALLOON 17
#define PIANO 20
#define REFRIGERATOR 22
#define ANVIL 24
#define SAUCER 29
#define ROCKET 32
#define WHALE 46
#define POWER_LINES 52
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
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern float G_h01_5E34;
extern float G_h01_5E38;
extern char G_h01_0A8A;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_55A4;
extern struct Sprite G_h01_55DA;
extern struct Sprite G_h01_5610;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56B2;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_571E;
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

/* The things that act by themselves: a balloon drops its load over the plane, a rocket starts from below, a
 * whale spouts and a saucer catches the plane in its beam. */
F_h05_1EFC(segment_index)
int segment_index;
{
    long unused;
    struct FlightObject *object;
    struct Sprite *broken_load;
    struct Sprite *load;
    int distance;
    int load_y;
    long unused_too;

    if (G_h01_5E64[segment_index].first_object == -1)
        return;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case BALLOON:
            G_h01_55A4.x = object->x;
            distance = object->y + object->height;
            if (G_h01_5E38 > (distance + 6))
                object->y++;
            else if (G_h01_5E38 < (distance - 6))
                object->y--;
            G_h01_55A4.y = object->y;
            F_h00_34E0(&G_h01_55A4);
            distance = (int)(G_h01_5E34 - object->x);
            load_y = object->y + object->height;
            if (object->state == 0 && distance > -100 && distance < 100 && G_h01_5E38 > load_y) {
                if (object[2].height + 12 < 160 - object[2].height) {
                    object[2].type = 2;
                    object->state = 1;
                    object[1].state = 2;
                }
            }
            if (object[2].state == PIANO) {
                load = &G_h01_567C;
                broken_load = &G_h01_56B2;
            } else if (object[2].state == REFRIGERATOR) {
                load = &G_h01_56E8;
                broken_load = &G_h01_571E;
            } else if (object[2].state == ANVIL) {
                load = &G_h01_5754;
                broken_load = &G_h01_5754;
            } else {
                load = &G_h01_578A;
                broken_load = &G_h01_578A;
            }
            switch (object->state) {
            case 0:
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                break;
            case 1:
                G_h01_5610.y =
                    G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_5610.x = G_h01_55A4.x + 16;
                load->x = G_h01_55A4.x + 8;
                object[2].y = G_h01_5610.y + 4;
                load->y = object[2].y;
                F_h00_34E0(load);
                F_h00_34E0(&G_h01_5610);
                if (--object[1].state == 0) {
                    F_h00_57D2(51);
                    object->state = 2;
                }
                break;
            case 2:
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                object[2].y = object[2].y + ++object[2].type;
                if (object[2].y > 160 - object[2].height) {
                    object[2].y = 160 - (object[2].height >> 1);
                    if (G_h01_5E64[segment_index].ground < 12) {
                        if (object[2].state == REFRIGERATOR)
                            object[2].y -= 4;
                        else if (object[2].state == PIANO)
                            object[2].y -= 5;
                        load->x = G_h01_55A4.x + 8;
                        load->y = object[2].y;
                        F_h00_34E0(load);
                        F_h00_34E0(&G_h01_55DA);
                        if (object[2].state == REFRIGERATOR)
                            object[2].y += 4;
                        else if (object[2].state == PIANO)
                            object[2].y += 5;
                        object[1].state = 8;
                        if (object[2].state == PIANO)
                            F_h00_57D2(40);
                        else if (object[2].state == REFRIGERATOR)
                            F_h00_57D2(41);
                        else if (object[2].state == ANVIL)
                            F_h00_57D2(56);
                        else
                            F_h00_57D2(52);
                        object->state = 3;
                        break;
                    }
                    if (object[2].state == PIANO)
                        object[2].y -= 5;
                    object[1].state = 2;
                    object->state = 4;
                }
                load->x = G_h01_55A4.x + 8;
                load->y = object[2].y;
                F_h00_34E0(load);
                F_h00_34E0(&G_h01_55DA);
                break;
            case 3:
                if (object[1].state > 5) {
                    broken_load->x = G_h01_55A4.x + 8;
                    broken_load->y = object[2].y - 2;
                    F_h00_34E0(broken_load);
                }
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object->state = 0;
                }
                break;
            case 4:
                F_h00_57D2(58);
                G_h01_5C32.x = G_h01_55A4.x - 12;
                G_h01_5C32.y = 160 - G_h01_5C32.frame_rows;
                F_h00_34E0(&G_h01_5C32);
                G_h01_55DA.x = G_h01_55A4.x + 16;
                object[1].y = G_h01_55A4.y + G_h01_55A4.frame_rows;
                G_h01_55DA.y = object[1].y;
                F_h00_34E0(&G_h01_55DA);
                if (--object[1].state == 0) {
                    object[2].type = 0;
                    object[1].state = 5;
                    object->state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case ROCKET:
            if (object->state == 0 && object[-1].timer == 3)
                object[-1].timer = 0;
            G_h01_5BFC.x = object[-1].x;
            G_h01_5BFC.y = object[-1].y;
            if (--object[-1].state == 0 && object[-1].timer < 2) {
                object[-1].state = 3;
                object[-1].timer++;
            }
            if (object[-1].state <= 0)
                object[-1].state = 3;
            G_h01_5BFC.frame = object[-1].timer;
            F_h00_34E0(&G_h01_5BFC);
            distance = (int)(G_h01_5E34 - (float)object[-1].x);
            if (distance < -128 || distance > 128 || G_h01_5E38 > 134) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0 && object[-1].timer == 2) {
                F_h00_57D2(42);
                object[-1].timer = 3;
                object->state = 1;
                object->y = 144;
                object->timer = 2;
            } else if (object->state == 3 && object->timer > 2) {
                object->timer = 0;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < 0) {
                object[-1].timer = 0;
                object->y = 144;
                object->state = 0;
                {
                    object++;
                    continue;
                }
            }
            if (object->y < G_h01_5E38 && object->state < 3) {
                F_h00_57D2(49);
                object[-1].timer = 0;
                object->state = 3;
                object->timer = 0;
            }
            switch (object->state) {
            case 1:
                G_h01_5646.frame = 0;
                G_h01_5646.x = object->x;
                G_h01_5646.y = object->y;
                object->y = object->y - 7;
                F_h00_34E0(&G_h01_5646);
                if (--object->timer == 0) {
                    object->timer = 2;
                    object->state = 2;
                }
                break;
            case 2:
                G_h01_5646.frame = 1;
                G_h01_5646.x = object->x;
                G_h01_5646.y = object->y;
                object->y = object->y - 7;
                F_h00_34E0(&G_h01_5646);
                if (--object->timer == 0) {
                    object->timer = 3;
                    object->state = 1;
                }
                break;
            case 3:
            case 4:
            case 5:
                if (object->state == 3)
                    object->timer++;
                G_h01_5BC6.frame = object->state - 3;
                G_h01_5BC6.x = object->x;
                G_h01_5BC6.y = object->y;
                F_h00_34E0(&G_h01_5BC6);
                object->state = object->state + 1;
                if (object->state > 5) {
                    object->state = 3;
                }
                break;
            default:
                break;
            }
            break;
        case WHALE:
            distance = (int)(G_h01_5E34 - object->x);
            if (G_h01_5E38 <
                    (160 - (G_h01_5A16.frame_rows + G_h01_5AB8.frame_rows)) ||
                distance < -120 || distance > 120) {
                if (object->state == 0) {
                    object++;
                    continue;
                }
            }
            if (object->state == 0) {
                object->state = 1;
                object[1].state = 1;
                {
                    object++;
                    continue;
                }
            }
            if (distance < -128 || distance > 128) {
                if (object->state < 6) {
                    object->state = 6;
                    object[1].state = 8;
                }
            }
            switch (object->state) {
            case 1:
                G_h01_5A4C.x = object->x;
                G_h01_5A4C.y = object->y;
                F_h00_34E0(&G_h01_5A4C);
                if (--object[1].state == 0) {
                    object->state = 2;
                    object[1].state = 2;
                }
                break;
            case 2:
                G_h01_5A82.x = object->x;
                G_h01_5A82.y = object->y;
                F_h00_34E0(&G_h01_5A82);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 2;
                }
                break;
            case 3:
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    F_h00_57D2(55);
                    object->state = 4;
                    object[1].state = 6;
                }
                break;
            case 4:
                G_h01_59E0.x = object->x;
                G_h01_59E0.y = object->y - G_h01_59E0.frame_rows;
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_59E0);
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    object->state = 5;
                    object[1].state = 8;
                }
                break;
            case 5:
                G_h01_5A16.x = object->x;
                G_h01_5A16.y = object->y - G_h01_5A16.frame_rows;
                G_h01_5AB8.x = object->x;
                G_h01_5AB8.y = object->y;
                F_h00_34E0(&G_h01_5A16);
                F_h00_34E0(&G_h01_5AB8);
                if (--object[1].state == 0) {
                    object->state = 3;
                    object[1].state = 6;
                }
                break;
            case 6:
                G_h01_5A82.x = object->x;
                G_h01_5A82.y = object->y;
                F_h00_34E0(&G_h01_5A82);
                if (--object[1].state == 0) {
                    object->state = 7;
                    object[1].state = 5;
                }
                break;
            case 7:
                G_h01_5A4C.x = object->x;
                G_h01_5A4C.y = object->y;
                F_h00_34E0(&G_h01_5A4C);
                if (--object[1].state == 0) {
                    object->state = 0;
                    object[1].state = 0;
                }
                break;
            default:
                break;
            }
            break;
        case SAUCER:
            distance = object->y + object->height;
            if (G_h01_5E38 > (distance + 6))
                object->y += 2;
            else if (G_h01_5E38 < (distance - 6))
                object->y -= 2;
            distance = 176 - G_h01_5908.frame_rows - object->height;
            if (object->y < -52)
                object->y = -52;
            else if (object->y > distance)
                object->y = distance;
            G_h01_589C.x = object->x;
            G_h01_589C.y = object->y;
            F_h00_34E0(&G_h01_589C);
            G_h01_5908.x = G_h01_589C.x + 7;
            object[1].x = G_h01_5908.x;
            G_h01_5908.y = G_h01_589C.y + G_h01_589C.frame_rows - 11;
            object[1].y = G_h01_5908.y;
            if ((G_h01_5E38 > G_h01_5908.y &&
                 G_h01_5E38 < (G_h01_5908.y + G_h01_5908.frame_rows) &&
                 G_h01_5E34 < (object->width + G_h01_589C.x + 16) &&
                 G_h01_5E34 > (G_h01_589C.x - 16) && F_h00_463E() % 100 > 5) ||
                G_h01_0A8A > 0) {
                F_h00_34E0(&G_h01_5908);
                object[1].state = 1;
                if (G_h01_0A8A == 0)
                    G_h01_0A8A = 10;
                else
                    G_h01_0A8A--;
            } else {
                object[1].state = 0;
            }
            break;
        case POWER_LINES:
            G_h01_5B24.x = object->x;
            G_h01_5B24.y = object->y;
            F_h00_34E0(&G_h01_5B24);
            break;
        default:
            break;
        }
        object++;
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
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
#define SHED_AT_START 26
#define SHED_AT_END 27
#define CLOUD 33
#define STORM_CLOUD 40
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define BARN 49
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
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern float G_h01_5E34;
extern int G_h01_2F10;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern int G_h01_0A7A;
extern int G_h01_0A7C;
extern int G_h01_2F1A;
extern int G_h01_2F1C;
extern int G_h01_2F18;
extern struct Sprite G_h01_54C8;
extern struct Sprite G_h01_54FE;
extern struct Sprite G_h01_5D40;
extern struct Sprite G_h01_5AEE;
extern struct Sprite G_h01_5534[2];
extern struct Sprite G_h01_57C0[2];
extern struct Sprite G_h01_582C;
extern struct Sprite G_h01_5862;

F_h05_2CD4(segment_index)
int segment_index;
{
    int unused;
    char picture;
    int distance;
    unsigned int chance;
    struct FlightObject *object;

    if (G_h01_5E64[segment_index].first_object == -1)
        return;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        switch (object->type) {
        case CLOUD:
            picture = object->state;
            G_h01_5534[picture].x = object->x;
            G_h01_5534[picture].y = object->y;
            F_h00_34E0(&G_h01_5534[picture]);
            break;
        case STORM_CLOUD:
            picture = object->state;
            G_h01_57C0[picture].x = object->x;
            G_h01_57C0[picture].y = object->y;
            F_h00_34E0(&G_h01_57C0[picture]);
            break;
        case SHED_AT_START:
            G_h01_54C8.x = object->x;
            G_h01_54C8.y = object->y;
            F_h00_34E0(&G_h01_54C8);
            break;
        case SHED_AT_END:
            G_h01_54FE.x = object->x;
            G_h01_54FE.y = object->y;
            F_h00_34E0(&G_h01_54FE);
            break;
        case WIND_SOCK:
            if (segment_index == 0)
                G_h01_5D40.x = object->x + 17;
            else
                G_h01_5D40.x = object->x + 62;
            G_h01_5D40.y = object->y;
            if (object->timer++ != 0) {
                object->timer = 0;
            } else {
                G_h01_5D40.frame = object->state;
                object->state = object->state + 1;
            }
            if (object->state > 2)
                object->state = F_h00_463E() % 3;
            F_h00_34E0(&G_h01_5D40);
            break;
        case SMALL_LIGHTNING:
            chance = F_h00_463E() % 100;
            distance = (int)(G_h01_5E34 - (float)object->x);
            if (object->state == 0 && object[1].state == 0 && chance < 10 && distance > -96 &&
                distance < 96) {
                F_h00_57D2(54);
                object->state = object->state + 1;
            } else if (object->state <= 1 && object->state != 0) {
                object->state = object->state + 1;
                G_h01_582C.x = object->x;
                G_h01_582C.y = object->y;
                F_h00_34E0(&G_h01_582C);
            }
            break;
        case LARGE_LIGHTNING:
            if ((object - 1)->state > 1) {
                (object - 1)->state = 0;
                object->state = object->state + 1;
                G_h01_5862.x = object->x;
                G_h01_5862.y = object->y;
                F_h00_34E0(&G_h01_5862);
            } else if (object->state > 0 && object->state < 2) {
                object->state = object->state + 1;
                G_h01_5862.x = object->x;
                G_h01_5862.y = object->y;
                F_h00_34E0(&G_h01_5862);
                if (object->state == 2)
                    object->state = 0;
            }
            break;
        case BARN:
            G_h01_2F1A = object->x;
            G_h01_2F1C = object->x + object->width;
            G_h01_2F18 = object->y + 16;
            if (G_h01_2F10 > G_h01_2F18 + 16 && G_h01_2F14 > G_h01_2F1A &&
                G_h01_2F16 < G_h01_2F1C) {
                G_h01_0A7A = 1;
            } else {
                G_h01_0A7A = 0;
                G_h01_0A7C = 0;
            }
            G_h01_5AEE.x = object->x;
            G_h01_5AEE.y = object->y;
            F_h00_34E0(&G_h01_5AEE);
            break;
        default:
            break;
        }
        object++;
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
extern int F_h00_307C();
extern unsigned int F_h00_463E();
extern int F_h00_57D2();
extern int G_h01_5E40;
extern struct Sprite G_h01_544E;
#define LOW_BYTE(value) ((char *)&value)[1]

/* A cloud turns the plane around and leaves it with another heading. */
F_h05_30EE()
{
    int i;
    int old_heading;
    int new_heading;
    int must_choose;

    old_heading = G_h01_5E40;
    new_heading = G_h01_5E40;
    must_choose = 1;
    F_h00_57D2(46);
    for (i = 0; i < 6 || must_choose; i++) {
        if (must_choose) {
            new_heading = F_h00_463E() & 15;
            if (new_heading != old_heading)
                must_choose = 0;
            if (i >= 6)
                i = 0;
        }
        G_h01_5E40 += 2;
        if (G_h01_5E40 > 15)
            G_h01_5E40 = 0;
        G_h01_544E.frame = LOW_BYTE(G_h01_5E40);
        F_h05_131C(&G_h01_544E);
        F_h00_307C();
    }
    if (new_heading == 4)
        new_heading = 5;
    G_h01_5E40 = new_heading;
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
extern long G_h01_46E6;
extern unsigned int F_h00_463E();
extern int F_h00_435E();
extern int F_h00_57D2();
#define BALLOON 17
#define SHED_AT_START 26
#define SHED_AT_END 27
#define RADIO_TOWER 28
#define BEAM 31
#define ROCKET 32
#define CLOUD 33
#define OTHER_CLOUD 34
#define MOUNTAIN 35
#define OTHER_MOUNTAIN 36
#define STORM_CLOUD 40
#define OTHER_STORM_CLOUD 41
#define SMALL_LIGHTNING 42
#define LARGE_LIGHTNING 43
#define SMALL_SPOUT 44
#define LARGE_SPOUT 45
#define BARN 49
#define POWER_LINES 52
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
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern int G_h01_5E42;
extern int G_h01_0A84;
extern float G_h01_5E34;
extern float G_h01_5E38;
extern float G_h01_0A7E;
extern int G_h01_5E40;
extern int G_h01_5E3E;
extern int G_h01_5E3C;
extern int G_h01_2F10;
extern int G_h01_2F12;
extern int G_h01_2F14;
extern int G_h01_2F16;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern char G_h01_0A88;
extern char G_h01_0A86;
extern char G_h01_0A87;
extern int G_h01_0A7A;
extern int G_h01_0A7C;
extern int G_h01_5E44;
extern int G_h01_5E46;
extern int G_h01_5E48;
extern int G_h01_5E4A;
extern int G_h01_0A8C;
extern int G_h01_0A8E;
extern int G_h01_0A90;
extern char G_h01_5E5A;
extern struct Sprite G_h01_5C68;

/* What the plane touches in its segment. Each object has a smaller outline than its picture. */
F_h05_318E()
{
    int unused_x;
    int unused_y;
    int segment_index;
    int unused;
    struct FlightObject *object;
    int left;
    int right;
    int top;
    int bottom;

    if (G_h01_5E58 && G_h01_5E52 >= G_h01_5E42 &&
        G_h01_5C68.x > 288)
        return 2;
    if (G_h01_0A8C != G_h01_0A84)
        G_h01_0A8C = 0;
    unused_x = (int)(G_h01_5E34 + 16);
    unused_y = (int)(G_h01_5E38 + 16);
    segment_index = G_h01_0A84;
    if (G_h01_5E64[segment_index].first_object == -1)
        return 0;
    object = &G_h01_606C[G_h01_5E64[segment_index].first_object];
    while (object->segment == segment_index) {
        if (G_h01_0A7A != 0) {
            if (G_h01_5E40 < 4 || G_h01_5E40 > 12)
                G_h01_5E40 = 0;
            else
                G_h01_5E40 = 8;
            if (G_h01_0A7C == 0) {
                G_h01_0A7A = 0;
                F_h00_57D2(57);
                G_h01_5E5A = 1;
                G_h01_46E6 += 50;
                G_h01_0A7C = 1;
            }
            return 0;
        }
        if (((object->type == SMALL_LIGHTNING || object->type == LARGE_LIGHTNING) && object->state == 0) ||
            ((object - 2)->type == BALLOON && ((object - 2)->state < 1 || (object - 2)->state > 3)) ||
            object->type == SHED_AT_START || object->type == WIND_SOCK) {
            object++;
            continue;
        }
        if ((object->type == SMALL_SPOUT && (object - 1)->state != 4) ||
            (object->type == LARGE_SPOUT && (object - 2)->state != 5)) {
            object++;
            continue;
        }
        if (object->type == BEAM && object->state == 0) {
            object++;
            continue;
        }
        top = object->y;
        bottom = object->y + object->height;
        left = object->x;
        right = object->x + object->width;
        switch (object->type) {
        case BALLOON:
            top += 10;
            left += 4;
            break;
        case STORM_CLOUD:
        case OTHER_STORM_CLOUD:
            bottom -= 5;
            top += 9;
            left += 20;
            right -= 20;
            break;
        case CLOUD:
        case OTHER_CLOUD:
            top += 9;
            left += 20;
            right -= 20;
            bottom += 3;
            break;
        case MOUNTAIN:
        case OTHER_MOUNTAIN:
            if (G_h01_0A7E > 7) {
                left = left + object->timer + 24;
                right = right + object->timer - 24;
            } else {
                left = left + object->timer + 30;
                right = right + object->timer - 30;
            }
            break;
        case RADIO_TOWER:
            if (G_h01_0A7E > 7) {
                left += 25;
                right -= 25;
            } else {
                left += 37;
                right -= 37;
            }
            break;
        case ROCKET:
            left -= 4;
            right += 4;
            break;
        case BEAM:
            left += 6;
            right -= 6;
            bottom -= 10;
            break;
        case SHED_AT_END:
            left += 8;
            top += 10;
            break;
        case POWER_LINES:
            left += 32;
            top += 6;
            break;
        case BARN:
            top += 16;
            bottom = top + 20;
            right = left + 80;
            left += 6;
            break;
        default:
            break;
        }
        if ((object - 2)->type == BALLOON && object->state != 20) {
            left -= 8;
            right += 8;
            top -= 8;
            bottom += 8;
        }
        if (G_h01_2F12 > top && G_h01_2F10 < bottom && G_h01_2F16 > left &&
            G_h01_2F14 < right) {
            if (G_h01_0A8C == G_h01_0A84 &&
                object->type == G_h01_0A8E)
                return 0;
            switch (object->type) {
            case SMALL_LIGHTNING:
            case LARGE_LIGHTNING:
                G_h01_5E38 = 136.0;
                G_h01_5E40 = (F_h00_463E() & 1) ? 8 : 0;
                G_h01_0A90 = 1;
                G_h01_0A8C = segment_index;
                G_h01_0A8E = object->type;
                F_h00_435E();
                G_h01_5E3E = 0;
                G_h01_5E3C = 0;
                return 0;
            case SMALL_SPOUT:
                G_h01_0A88 = 1;
                break;
            case POWER_LINES:
                G_h01_5E44 = object->x + 64;
                G_h01_5E46 = object->y + 8;
                G_h01_5E48 = object->x + 48;
                G_h01_5E4A = object->y + 35;
                G_h01_0A90 = 1;
                G_h01_0A87 = 1;
                return 0;
            case LARGE_SPOUT:
                G_h01_0A88 = 2;
                break;
            case BEAM:
                G_h01_0A86 = 1;
                break;
            case SHED_AT_END:
                G_h01_5E34 = 288.0;
                return 1;
            case CLOUD:
            case OTHER_CLOUD:
            case STORM_CLOUD:
            case OTHER_STORM_CLOUD:
                F_h05_30EE();
                if (G_h01_5E40 > 8 && G_h01_5E40 < 16)
                    G_h01_0A7E = 1.0;
                G_h01_0A90 = 1;
                G_h01_0A8C = segment_index;
                G_h01_0A8E = object->type;
                return 0;
            case RADIO_TOWER:
                G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                F_h00_57D2(53);
                return 0;
            case MOUNTAIN:
            case OTHER_MOUNTAIN:
                G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                F_h00_57D2(50);
                return 0;
            case BARN:
                if (G_h01_2F14 > left && G_h01_2F16 < right) {
                    if (G_h01_2F10 < top) {
                        if (G_h01_5E40 > 8)
                            G_h01_5E40 = 16 - G_h01_5E40;
                        else if (G_h01_5E40 == 0)
                            G_h01_5E40 = 2;
                        else if (G_h01_5E40 == 8)
                            G_h01_5E40 = 6;
                    } else {
                        if (G_h01_5E40 < 4 || G_h01_5E40 > 12)
                            G_h01_5E40 = 0;
                        else
                            G_h01_5E40 = 8;
                    }
                } else {
                    G_h01_5E40 = (G_h01_5E40 + 8) & 15;
                }
                G_h01_0A90 = 1;
                F_h00_57D2(50);
                return 0;
            default:
                F_h00_57D2(66);
                break;
            }
            G_h01_5E40 = F_h00_463E() & 15;
            G_h01_0A8C = segment_index;
            G_h01_0A8E = object->type;
            G_h01_0A90 = 1;
            if (G_h01_5E40 > 8 && G_h01_5E40 < 16)
                G_h01_0A7E = 1.0;
            if (G_h01_5E38 >= 144)
                G_h01_5E40 = 0;
        }
        object++;
    }
    return 0;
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
extern char G_h01_46E1;
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_34E0();
extern int F_h00_09C0();
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define SEGMENTS_A_DAY 42
extern int G_h01_5E42;
extern int G_h01_0A84;
extern int G_h01_5E56;
extern char G_h01_5E58;
extern int G_h01_5E52;
extern struct Sprite G_h01_593E;
extern struct Sprite G_h01_5974;
extern struct Sprite G_h01_59AA;
extern struct Sprite G_h01_5C9E;

/* The day, and how far the plane and the rival have come. */
F_h05_3836()
{
    float segment;
    float segments;

    segment = (float)G_h01_0A84;
    segments = (float)G_h01_5E42;
    *G_h01_5370 = 4;
    DRAW_LINE(0, 176, 319, 176);
    DRAW_LINE(0, 199, 319, 199);
    DRAW_LINE(0, 177, 0, 199);
    DRAW_LINE(319, 177, 319, 199);
    F_h00_34E0(&G_h01_593E);
    if (G_h01_5E56 + SEGMENTS_A_DAY <= G_h01_0A84) {
        G_h01_46E1++;
        G_h01_5E56 += SEGMENTS_A_DAY;
    }
    if (G_h01_46E1 < 10)
        F_h00_09C0(18, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
    else
        F_h00_09C0(14, 184, (long)(G_h01_46E1 > 30 ? 30 : G_h01_46E1), 7, 1, 0);
    F_h00_34E0(&G_h01_5974);
    if (G_h01_5E58) {
        G_h01_59AA.x = (int)(segment / segments * 208.0 + 72.0);
        G_h01_59AA.y = 177;
        F_h00_34E0(&G_h01_59AA);
        G_h01_5C9E.x = (int)((float)G_h01_5E52 / segments * 208.0 + 72.0);
        G_h01_5C9E.y = 186;
        F_h00_34E0(&G_h01_5C9E);
    } else {
        G_h01_59AA.x = (int)(segment / segments * 208.0 + 72.0);
        G_h01_59AA.y = 182;
        F_h00_34E0(&G_h01_59AA);
    }
}


/* A plane too slow to fly sinks over its nearer side. */
F_h05_3A9E(heading)
int heading;
{
    if (heading > 0 && heading < 4)
        --heading;
    else if (heading == 0)
        heading = 15;
    else if (heading > 13 && heading <= 15)
        --heading;
    else if (heading >= 5 && heading <= 10)
        ++heading;
    return heading;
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
extern int F_h00_307C();
extern int F_h00_34E0();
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
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern int G_h01_5E42;
extern struct Sprite G_h01_54FE;

F_h05_3AF6()
{
    int i;
    struct FlightObject *shed;
    int shed_y;

    shed = &G_h01_606C[G_h01_5E64[G_h01_5E42].first_object];
    shed_y = shed->y;
    for (i = 0; i < 26; i++) {
        G_h01_54FE.y = shed_y - 2;
        F_h00_34E0(&G_h01_54FE);
        F_h00_307C();
        G_h01_54FE.y = shed_y + 2;
        F_h00_34E0(&G_h01_54FE);
        F_h00_307C();
    }
    G_h01_54FE.y = shed_y;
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
extern int F_h00_0FDE();
extern long F_h00_291E();
extern unsigned int F_h00_463E();
#define RUNWAY 15
#define END_OF_RUNWAY 16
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
extern long G_h01_5484[17];
extern int G_h01_5E42;
extern char G_h01_5E58;
extern char G_h01_5E5F;
extern char G_h01_5E61;
extern char G_h01_5E60;
extern char G_h01_5E62;
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_58D2;
extern struct Sprite G_h01_5B90;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_5C68;
extern struct Sprite G_h01_5C9E;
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
extern struct Sprite G_h01_5610;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56B2;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_571E;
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

/* Chooses the ground in quarters of the course, then the big objects, and loads their pictures. */
F_h05_3B6C()
{
    unsigned int choice;
    int j;
    int next_segment;
    int quarter;
    unsigned int ground;
    unsigned int other_ground;

    ground = 0;
    G_h01_5E5F = 0;
    G_h01_5E61 = 0;
    G_h01_5E60 = 0;
    G_h01_5E62 = 0;
    for (j = 0; j < 130; j++) {
        G_h01_5E64[j].first_object = -1;
        G_h01_5E64[j].ground = 0;
    }
    for (j = 0; j < 260; j++) {
        G_h01_606C[j].segment = -1;
        G_h01_606C[j].type = -1;
    }
    next_segment = 0;
    quarter = G_h01_5E42 / 4;
    ground = F_h00_463E() % 100;
    if (ground < 8)
        ground = 7;
    else if (ground < 14)
        ground = 3;
    else if (ground < 18)
        ground = 1;
    else
        ground = 20;
    F_h05_42E6(quarter, ground, &next_segment);

    choice = F_h00_463E() % 100;
    if (choice < 33) {
        choice = F_h00_463E() & 1;
        if (choice == 1) {
            F_h05_42E6(quarter, 21, &next_segment);
            F_h05_42E6(quarter, ground, &next_segment);
        } else {
            F_h05_42E6(quarter, ground, &next_segment);
            F_h05_42E6(quarter, 21, &next_segment);
        }
        if (ground != 20) {
            ground = F_h00_463E() % 100;
            if (ground < 10)
                ground = 7;
            else if (ground < 20)
                ground = 3;
            else if (ground < 30)
                ground = 1;
            else
                ground = 20;
        }
        F_h05_42E6(quarter, ground, &next_segment);
    } else if (choice < 66) {
        for (j = 0; j < 2; j++)
            F_h05_42E6(quarter, 21, &next_segment);
        F_h05_42E6(quarter, ground, &next_segment);
    } else {
        for (j = 0; j < 3; j++) {
            if (ground != 20 && j == 1) {
                other_ground = F_h00_463E() % 100;
                if (other_ground < 10)
                    other_ground = 7;
                else if (ground < 20)
                    other_ground = 3;
                else if (ground < 30)
                    other_ground = 1;
                else
                    other_ground = 20;
                F_h05_42E6(quarter, other_ground, &next_segment);
            } else {
                F_h05_42E6(quarter, ground, &next_segment);
            }
        }
    }

    G_h01_5E64[0].ground = RUNWAY;
    G_h01_5E64[1].ground = END_OF_RUNWAY;
    G_h01_5E64[G_h01_5E42 - 1].ground = RUNWAY;
    G_h01_5E64[G_h01_5E42].ground = END_OF_RUNWAY;

    for (j = 0; j < 17; j++)
        G_h01_5484[j] = 0;
    F_h00_0FDE(1);
    G_h01_5484[0] = F_h00_291E(0, G_h01_5484[0]);
    G_h01_5484[1] = F_h00_291E(1, G_h01_5484[1]);
    G_h01_5484[2] = F_h00_291E(2, G_h01_5484[2]);
    G_h01_5484[3] = F_h00_291E(3, G_h01_5484[3]);
    G_h01_5484[4] = F_h00_291E(4, G_h01_5484[4]);
    G_h01_5484[5] = F_h00_291E(5, G_h01_5484[5]);
    G_h01_5484[6] = F_h00_291E(6, G_h01_5484[6]);
    G_h01_5484[7] = F_h00_291E(7, G_h01_5484[7]);
    G_h01_5484[8] = F_h00_291E(8, G_h01_5484[8]);
    G_h01_5484[9] = F_h00_291E(9, G_h01_5484[9]);
    G_h01_5484[10] = F_h00_291E(10, G_h01_5484[10]);
    G_h01_5484[11] = F_h00_291E(11, G_h01_5484[11]);
    G_h01_5484[12] = F_h00_291E(12, G_h01_5484[12]);
    G_h01_5484[13] = F_h00_291E(13, G_h01_5484[13]);
    G_h01_5484[14] = F_h00_291E(14, G_h01_5484[14]);
    G_h01_5484[15] = F_h00_291E(15, G_h01_5484[15]);
    G_h01_5484[16] = F_h00_291E(16, G_h01_5484[16]);

    F_h00_291E(17, &G_h01_55A4);
    F_h00_291E(18, &G_h01_55DA);
    F_h00_291E(19, &G_h01_5610);
    F_h00_291E(20, &G_h01_567C);
    F_h00_291E(21, &G_h01_56B2);
    F_h00_291E(22, &G_h01_56E8);
    F_h00_291E(23, &G_h01_571E);
    F_h00_291E(24, &G_h01_5754);
    F_h00_291E(25, &G_h01_578A);
    F_h00_291E(26, &G_h01_54C8);
    F_h00_291E(27, &G_h01_54FE);
    F_h00_291E(32, &G_h01_5646);
    F_h00_291E(33, G_h01_5534);
    F_h00_291E(34, &G_h01_5534[1]);

    G_h01_55A0 = 0;
    if ((choice = F_h00_463E() % 6) == 0) {
        G_h01_55A0 = F_h00_291E(35, G_h01_55A0);
        G_h01_5E61 = 1;
    } else if (choice == 1) {
        G_h01_55A0 = F_h00_291E(36, G_h01_55A0);
        G_h01_5E61 = 2;
    } else if (choice == 2) {
        G_h01_55A0 = F_h00_291E(37, G_h01_55A0);
        G_h01_5E61 = 3;
    } else if (choice == 3) {
        G_h01_55A0 = F_h00_291E(38, G_h01_55A0);
        G_h01_5E61 = 4;
    } else if (choice == 4) {
        G_h01_55A0 = F_h00_291E(39, G_h01_55A0);
        G_h01_5E61 = 5;
    } else {
        G_h01_5898 = 0;
        G_h01_5898 = F_h00_291E(28, G_h01_5898);
        G_h01_5E60 = 1;
    }

    if (G_h01_5E58 != 0) {
        F_h00_291E(59, &G_h01_5C68);
        F_h00_291E(60, &G_h01_5C9E);
    } else if (F_h00_463E() % 100 < 90) {
        if (G_h01_5E61 != 3 && G_h01_5E61 != 5 &&
            G_h01_5E60 == 0)
            F_h00_291E(40, G_h01_57C0);
        else
            F_h00_291E(41, G_h01_57C0);
        F_h00_291E(41, &G_h01_57C0[1]);
        F_h00_291E(42, &G_h01_582C);
        F_h00_291E(43, &G_h01_5862);
        G_h01_5E5F = 1;
    } else if (G_h01_5E61 != 3 && G_h01_5E61 != 5 &&
               G_h01_5E60 == 0) {
        F_h00_291E(29, &G_h01_589C);
        F_h00_291E(30, &G_h01_58D2);
        F_h00_291E(31, &G_h01_5908);
        G_h01_5E62 = 1;
    }

    F_h00_291E(44, &G_h01_59E0);
    F_h00_291E(45, &G_h01_5A16);
    F_h00_291E(46, &G_h01_5A4C);
    F_h00_291E(47, &G_h01_5A82);
    F_h00_291E(48, &G_h01_5AB8);
    F_h00_291E(49, &G_h01_5AEE);
    F_h00_291E(52, &G_h01_5B24);
    F_h00_291E(53, &G_h01_5B5A);
    F_h00_291E(54, &G_h01_5B90);
    F_h00_291E(55, &G_h01_5BC6);
    F_h00_291E(56, &G_h01_5BFC);
    F_h00_291E(57, &G_h01_5C32);
    F_h00_291E(58, &G_h01_5D40);
    F_h05_467E(G_h01_5E42);
}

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

struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};

F_h05_5BBC(segment, y, type, state, width, height, object, count)
char segment, type, state;
int y, width, height;
struct FlightObject *object;
int *count;
{
    object->segment = segment;
    object->y = y;
    object->type = type;
    object->state = state;
    object->width = width;
    object->height = height;
    *count = *count + 1;
}


F_h05_5C08(mountain, saucer, cloud, storm, whale, lines, rocket, tower, balloon, barn,
                  new_mountain, new_saucer, new_cloud, new_storm, new_whale, new_lines, new_rocket, new_tower, new_balloon, new_barn)
char *mountain, *saucer, *cloud, *storm, *whale, *lines, *rocket, *tower, *balloon, *barn;
char new_mountain, new_saucer, new_cloud, new_storm, new_whale, new_lines, new_rocket, new_tower, new_balloon, new_barn;
{
    *mountain = new_mountain;
    *saucer = new_saucer;
    *cloud = new_cloud;
    *storm = new_storm;
    *whale = new_whale;
    *lines = new_lines;
    *rocket = new_rocket;
    *tower = new_tower;
    *balloon = new_balloon;
    *barn = new_barn;
}

