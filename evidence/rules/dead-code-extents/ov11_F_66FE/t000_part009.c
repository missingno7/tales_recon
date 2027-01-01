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
extern long G_h01_46CE;
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3C0E();
extern int F_h00_3BD2();
extern int F_h00_3674();
extern long F_h00_86DC();
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Level {
    int length;
    char *text;
};
extern int G_h01_7A94;
extern int G_h01_12FE;
extern struct Level *G_h01_7A96;
extern char G_h01_7A9A[4000];
extern int G_h01_8A3A;
extern int G_h01_8A3E;
extern int G_h01_8A40;
extern int G_h01_8A42;
extern int G_h01_8A3C;
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;
extern struct Sprite *G_h01_9F5A;
extern struct Sprite *G_h01_9F5E;
extern struct Sprite *G_h01_9F62;
extern struct Sprite *G_h01_9FA2;
extern struct Sprite *G_h01_9F6A;
extern struct Sprite *G_h01_9F6E;
extern struct Sprite *G_h01_9F82;
extern struct Sprite *G_h01_9F7E;
extern struct Sprite *G_h01_9F9E;
extern struct Sprite *G_h01_9F66;
extern struct Sprite *G_h01_9F8A;
extern struct Sprite *G_h01_9F76;
extern struct Sprite *G_h01_9F92;
extern struct Sprite *G_h01_9F96;
extern struct Sprite *G_h01_9F9A;
extern struct Step G_h01_94EC[10];
extern struct Step G_h01_958C[10];
extern struct Step G_h01_962C[8];
extern struct Step G_h01_96AC[8];
extern struct Step G_h01_972C[3];
extern struct Step G_h01_975C[3];
extern struct Step G_h01_978C[7];
extern struct Step G_h01_97FC[7];
extern struct Step G_h01_986C[5];
extern struct Step G_h01_98BC[9];
extern struct Step G_h01_99DC[2];
extern struct Step G_h01_99FC[2];
extern struct Step G_h01_9ABC[3];
extern struct Step G_h01_9AEC[1];
extern struct Step G_h01_9A1C[5];
extern struct Step G_h01_9A6C[5];
extern struct Step G_h01_9AFC[5];
extern struct Step G_h01_9B4C[7];
extern struct Step G_h01_9BBC[7];
extern struct Step G_h01_9C2C[6];
extern long G_h01_9FA6;

/* Loads the level, once. The steps of the player's and the platforms' animations are written out here. */
F_h11_15C8(is_first)
int is_first;
{
    int i;

    G_h01_8A3E = 0;
    G_h01_8A40 = 0;
    G_h01_8A42 = 0;
    G_h01_8A3C = 3;
    G_h01_12FE = 0;
    if (is_first) {
        G_h01_9FA6 = G_h01_46DA;
        F_h00_0FDE(2);
        G_h01_46DA = F_h00_86DC("DT2:jg.arc", 1005L);
        F_h00_2816(G_h01_46DA);
        if (G_h01_7A94 == 0)
            G_h01_7A96 = F_h00_291E(1, 0L);
        else if (G_h01_7A94 == 1)
            G_h01_7A96 = F_h00_291E(2, 0L);
        else
            G_h01_7A96 = F_h00_291E(3, 0L);
        G_h01_8A3A = G_h01_7A96->length;
        if (G_h01_8A3A > 4000)
            F_h00_3674(2212);
        for (i = 0; i < G_h01_8A3A; i++)
            G_h01_7A9A[i] = G_h01_7A96->text[i];
        F_h00_3C0E(G_h01_7A96);
        F_h11_20F2(G_h01_7A9A);
        F_h11_6080(G_h01_7A9A);
        F_h11_506A(G_h01_7A9A);
        F_h11_67B0(G_h01_7A9A);
        F_h11_6A44(G_h01_7A9A);
        F_h11_2C96(G_h01_7A9A);
        F_h11_7194(G_h01_7A9A);
        F_h11_3926(G_h01_7A9A);
        F_h00_291E(4, G_h01_46CE);
        G_h01_9F5A = F_h00_291E(7, 0L);
        F_h11_49EA();
        F_h00_3BD2(G_h01_9F5A);
        G_h01_9F8E = F_h00_291E(0, 0L);
        G_h01_9F4E = F_h00_291E(5, 0L);
        G_h01_9F52 = F_h00_291E(6, 0L);
        G_h01_9F56 = F_h00_291E(17, 0L);
        G_h01_9F5E = F_h00_291E(8, 0L);
        G_h01_9F62 = F_h00_291E(9, 0L);
        G_h01_9F6A = F_h00_291E(11, 0L);
        G_h01_9F82 = F_h00_291E(12, 0L);
        G_h01_9F7E = F_h00_291E(13, 0L);
        G_h01_9F6E = F_h00_291E(14, 0L);
        G_h01_9F66 = F_h00_291E(10, 0L);
        G_h01_9F76 = F_h00_291E(15, 0L);
        G_h01_9F8A = F_h00_291E(16, 0L);
        G_h01_9F9E = F_h00_291E(18, 0L);
        G_h01_9FA2 = F_h00_291E(19, 0L);
        G_h01_9FA2->frame = 0;
        G_h01_9F92 = F_h00_291E(20, 0L);
        G_h01_9F96 = F_h00_291E(21, 0L);
        G_h01_9F9A = F_h00_291E(22, 0L);
        G_h01_9F96->x = 8;
        G_h01_9F96->y = 178;
        G_h01_9F96->frame = 0;
        G_h01_9F9A->x = 40;
        G_h01_9F9A->y = 177;
        G_h01_9F9A->frame = 0;
        for (i = 0; i < 5; i++) {
            G_h01_986C[i].sprite = G_h01_9F4E;
        }
        G_h01_986C[0].frame = 20;
        G_h01_986C[1].frame = 24;
        for (i = 0; i < 10; i++) {
            G_h01_94EC[i].sprite = G_h01_9F4E;
        }
        G_h01_94EC[0].sprite = G_h01_9F4E;
        G_h01_94EC[0].frame = 0;
        G_h01_94EC[0].x = 16;
        G_h01_94EC[1].frame = 1;
        G_h01_94EC[2].frame = 2;
        G_h01_94EC[3].frame = 3;
        G_h01_94EC[4].frame = 4;
        G_h01_94EC[5].frame = 5;
        G_h01_94EC[5].x = 16;
        G_h01_94EC[6].frame = 6;
        G_h01_94EC[7].frame = 7;
        G_h01_94EC[8].frame = 8;
        G_h01_94EC[9].frame = 9;
        for (i = 0; i < 10; i++) {
            G_h01_958C[i].sprite = G_h01_9F4E;
        }
        G_h01_958C[0].sprite = G_h01_9F4E;
        G_h01_958C[0].frame = 10;
        G_h01_958C[0].x = -16;
        G_h01_958C[1].frame = 11;
        G_h01_958C[2].frame = 12;
        G_h01_958C[3].frame = 13;
        G_h01_958C[4].frame = 14;
        G_h01_958C[5].frame = 15;
        G_h01_958C[5].x = -16;
        G_h01_958C[6].frame = 16;
        G_h01_958C[7].frame = 17;
        G_h01_958C[8].frame = 18;
        G_h01_958C[9].frame = 19;
        for (i = 0; i < 8; i++) {
            G_h01_962C[i].sprite = G_h01_9F4E;
        }
        G_h01_962C[0].frame = 21;
        G_h01_962C[0].x = 10;
        G_h01_962C[0].y = 0;
        G_h01_962C[1].frame = 20;
        G_h01_962C[1].x = 2;
        G_h01_962C[1].y = -12;
        G_h01_962C[2].frame = 7;
        G_h01_962C[2].x = 2;
        G_h01_962C[2].y = 12;
        G_h01_962C[2].sprite = G_h01_9F56;
        G_h01_962C[3].frame = 7;
        G_h01_962C[3].x = 2;
        G_h01_962C[3].y = 8;
        G_h01_962C[3].sprite = G_h01_9F56;
        G_h01_962C[4].frame = 7;
        G_h01_962C[4].x = 2;
        G_h01_962C[4].y = 10;
        G_h01_962C[4].sprite = G_h01_9F56;
        G_h01_962C[5].frame = 7;
        G_h01_962C[5].x = 2;
        G_h01_962C[5].y = 14;
        G_h01_962C[5].sprite = G_h01_9F56;
        G_h01_962C[6].frame = 21;
        G_h01_962C[6].x = 10;
        G_h01_962C[6].y = 0;
        G_h01_962C[7].frame = 20;
        G_h01_962C[7].x = -10;
        G_h01_962C[7].y = 0;
        for (i = 0; i < 8; i++) {
            G_h01_96AC[i].sprite = G_h01_9F4E;
        }
        G_h01_96AC[0].frame = 25;
        G_h01_96AC[0].x = -10;
        G_h01_96AC[0].y = 0;
        G_h01_96AC[1].frame = 24;
        G_h01_96AC[1].x = -2;
        G_h01_96AC[1].y = -12;
        G_h01_96AC[2].frame = 3;
        G_h01_96AC[2].x = -2;
        G_h01_96AC[2].y = 12;
        G_h01_96AC[2].sprite = G_h01_9F56;
        G_h01_96AC[3].frame = 3;
        G_h01_96AC[3].x = -2;
        G_h01_96AC[3].y = 8;
        G_h01_96AC[3].sprite = G_h01_9F56;
        G_h01_96AC[4].frame = 3;
        G_h01_96AC[4].x = -2;
        G_h01_96AC[4].y = 10;
        G_h01_96AC[4].sprite = G_h01_9F56;
        G_h01_96AC[5].frame = 3;
        G_h01_96AC[5].x = -2;
        G_h01_96AC[5].y = 14;
        G_h01_96AC[5].sprite = G_h01_9F56;
        G_h01_96AC[6].frame = 25;
        G_h01_96AC[6].x = -10;
        G_h01_96AC[6].y = 0;
        G_h01_96AC[7].frame = 24;
        G_h01_96AC[7].x = 10;
        G_h01_96AC[7].y = 0;
        for (i = 0; i < 3; i++) {
            G_h01_972C[i].sprite = G_h01_9F4E;
            G_h01_975C[i].sprite = G_h01_9F4E;
        }
        G_h01_972C[0].frame = 21;
        G_h01_972C[0].x = 16;
        G_h01_972C[1].frame = 22;
        G_h01_972C[1].x = 0;
        G_h01_972C[1].duration = 7;
        G_h01_972C[2].frame = 20;
        G_h01_972C[2].x = -16;
        G_h01_975C[0].frame = 25;
        G_h01_975C[0].x = -16;
        G_h01_975C[1].frame = 26;
        G_h01_975C[1].x = 0;
        G_h01_975C[1].duration = 7;
        G_h01_975C[2].frame = 24;
        G_h01_975C[2].x = 16;
        for (i = 0; i < 7; i++) {
            G_h01_978C[i].sprite = G_h01_9F52;
        }
        G_h01_978C[0].frame = 4;
        G_h01_978C[0].y = -8;
        G_h01_978C[1].frame = 5;
        G_h01_978C[1].y = -12;
        G_h01_978C[2].frame = 6;
        G_h01_978C[2].y = -8;
        G_h01_978C[3].frame = 7;
        G_h01_978C[3].y = -6;
        G_h01_978C[4].frame = 8;
        G_h01_978C[4].y = 0;
        G_h01_978C[5].frame = 7;
        G_h01_978C[5].y = 0;
        G_h01_978C[6].frame = 4;
        G_h01_978C[6].y = -21;
        for (i = 0; i < 7; i++) {
            G_h01_97FC[i].sprite = G_h01_9F52;
        }
        G_h01_97FC[0].frame = 4;
        G_h01_97FC[0].y = 3;
        G_h01_97FC[1].frame = 7;
        G_h01_97FC[1].y = 14;
        G_h01_97FC[2].frame = 8;
        G_h01_97FC[2].y = 0;
        G_h01_97FC[3].frame = 7;
        G_h01_97FC[3].y = 0;
        G_h01_97FC[4].frame = 6;
        G_h01_97FC[4].y = 6;
        G_h01_97FC[5].frame = 5;
        G_h01_97FC[5].y = 10;
        G_h01_97FC[6].frame = 4;
        G_h01_97FC[6].y = 6;
        for (i = 0; i < 7; i++) {
            G_h01_9B4C[i].sprite = G_h01_9F52;
        }
        G_h01_9B4C[0].frame = 4;
        G_h01_9B4C[0].y = -7;
        G_h01_9B4C[1].frame = 5;
        G_h01_9B4C[1].y = 3;
        G_h01_9B4C[2].frame = 6;
        G_h01_9B4C[2].y = -7;
        G_h01_9B4C[3].frame = 7;
        G_h01_9B4C[3].y = -6;
        G_h01_9B4C[4].frame = 8;
        G_h01_9B4C[4].y = 0;
        G_h01_9B4C[5].frame = 7;
        G_h01_9B4C[5].y = 0;
        G_h01_9B4C[6].frame = 4;
        G_h01_9B4C[6].y = -22;
        for (i = 0; i < 7; i++) {
            G_h01_9BBC[i].sprite = G_h01_9F52;
        }
        G_h01_9BBC[0].frame = 4;
        G_h01_9BBC[0].y = -7;
        G_h01_9BBC[1].frame = 7;
        G_h01_9BBC[1].y = 23;
        G_h01_9BBC[2].frame = 8;
        G_h01_9BBC[2].y = 0;
        G_h01_9BBC[3].frame = 7;
        G_h01_9BBC[3].y = 0;
        G_h01_9BBC[4].frame = 6;
        G_h01_9BBC[4].y = 6;
        G_h01_9BBC[5].frame = 5;
        G_h01_9BBC[5].y = 8;
        G_h01_9BBC[6].frame = 4;
        G_h01_9BBC[6].y = -4;
        for (i = 0; i < 9; i++) {
            G_h01_98BC[i].sprite = G_h01_9F56;
        }
        G_h01_98BC[0].frame = 4;
        G_h01_98BC[1].frame = 5;
        G_h01_98BC[2].frame = 0;
        G_h01_98BC[2].sprite = G_h01_9F52;
        G_h01_98BC[2].x = 5;
        G_h01_98BC[2].y = -14;
        G_h01_98BC[3].frame = 0;
        G_h01_98BC[3].sprite = G_h01_9F52;
        G_h01_98BC[3].x = 5;
        G_h01_98BC[3].y = -12;
        G_h01_98BC[4].frame = 0;
        G_h01_98BC[4].sprite = G_h01_9F52;
        G_h01_98BC[4].x = 5;
        G_h01_98BC[4].y = -10;
        G_h01_98BC[5].frame = 7;
        G_h01_98BC[5].x = 5;
        G_h01_98BC[5].y = -8;
        G_h01_98BC[6].frame = 7;
        G_h01_98BC[6].x = 5;
        G_h01_98BC[6].y = 2;
        G_h01_98BC[7].frame = 6;
        G_h01_98BC[7].x = 13;
        G_h01_98BC[7].y = 3;
        G_h01_98BC[8].frame = 20;
        G_h01_98BC[8].sprite = G_h01_9F4E;
        G_h01_98BC[8].x = -10;
        G_h01_98BC[8].y = 4;
        G_h01_9AEC[0].sprite = G_h01_9F52;
        G_h01_9AEC[0].frame = 9;
        G_h01_9AEC[0].duration = 5;
        G_h01_99DC[0].sprite = G_h01_9F56;
        G_h01_99DC[0].frame = 5;
        G_h01_99DC[1].sprite = G_h01_9F52;
        G_h01_99DC[1].frame = 0;
        G_h01_99DC[1].x = 4;
        G_h01_99DC[1].y = -7;
        G_h01_99FC[0].sprite = G_h01_9F56;
        G_h01_99FC[0].frame = 1;
        G_h01_99FC[1].sprite = G_h01_9F52;
        G_h01_99FC[1].frame = 2;
        G_h01_99FC[1].x = -4;
        G_h01_99FC[1].y = -7;
        for (i = 0; i < 5; i++) {
            G_h01_9A6C[i].sprite = G_h01_9F4E;
        }
        G_h01_9A6C[0].frame = 21;
        G_h01_9A6C[0].x = 14;
        G_h01_9A6C[1].frame = 4;
        G_h01_9A6C[1].x = -8;
        G_h01_9A6C[1].sprite = G_h01_9F56;
        G_h01_9A6C[2].frame = 7;
        G_h01_9A6C[2].duration = 8;
        G_h01_9A6C[2].y = -24;
        G_h01_9A6C[2].x = -8;
        G_h01_9A6C[2].sprite = G_h01_9F56;
        G_h01_9A6C[3].frame = 4;
        G_h01_9A6C[3].x = 8;
        G_h01_9A6C[3].y = 24;
        G_h01_9A6C[3].sprite = G_h01_9F56;
        G_h01_9A6C[4].frame = 21;
        G_h01_9A6C[4].x = 8;
        for (i = 0; i < 5; i++) {
            G_h01_9A1C[i].sprite = G_h01_9F4E;
        }
        G_h01_9A1C[0].frame = 25;
        G_h01_9A1C[0].x = -14;
        G_h01_9A1C[1].frame = 0;
        G_h01_9A1C[1].x = 8;
        G_h01_9A1C[1].sprite = G_h01_9F56;
        G_h01_9A1C[2].frame = 3;
        G_h01_9A1C[2].duration = 8;
        G_h01_9A1C[2].y = -24;
        G_h01_9A1C[2].x = 6;
        G_h01_9A1C[2].sprite = G_h01_9F56;
        G_h01_9A1C[3].frame = 0;
        G_h01_9A1C[3].x = -6;
        G_h01_9A1C[3].y = 24;
        G_h01_9A1C[3].sprite = G_h01_9F56;
        G_h01_9A1C[4].frame = 25;
        G_h01_9A1C[4].x = -8;
        for (i = 0; i < 3; i++) {
            G_h01_9ABC[i].sprite = G_h01_9F52;
        }
        G_h01_9ABC[0].frame = 4;
        G_h01_9ABC[0].y = -8;
        G_h01_9ABC[1].frame = 5;
        G_h01_9ABC[2].frame = 4;
        for (i = 0; i < 5; i++) {
            G_h01_9AFC[i].sprite = G_h01_9F8E;
            G_h01_9AFC[i].duration = 3;
        }
        G_h01_9AFC[0].frame = 0;
        G_h01_9AFC[0].x = -23;
        G_h01_9AFC[1].frame = 1;
        G_h01_9AFC[2].frame = 2;
        G_h01_9AFC[3].frame = 3;
        G_h01_9AFC[4].frame = 4;
        for (i = 0; i < 6; i++) {
            G_h01_9C2C[i].sprite = G_h01_9F62;
            G_h01_9C2C[i].y = -6;
        }
        G_h01_9C2C[0].frame = 0;
        G_h01_9C2C[0].tilt = 0;
        G_h01_9C2C[0].duration = 1;
        G_h01_9C2C[1].frame = 1;
        G_h01_9C2C[1].tilt = 10;
        G_h01_9C2C[1].duration = 1;
        G_h01_9C2C[2].frame = 2;
        G_h01_9C2C[2].duration = 4;
        G_h01_9C2C[2].tilt = 23;
        G_h01_9C2C[3].frame = 1;
        G_h01_9C2C[3].duration = 1;
        G_h01_9C2C[3].tilt = 10;
        G_h01_9C2C[4].frame = 0;
        G_h01_9C2C[4].tilt = 0;
        G_h01_9C2C[4].duration = 1;
        G_h01_9C2C[5].frame = 3;
        G_h01_9C2C[5].duration = 3;
        G_h01_9C2C[5].tilt = -4;
    }
}
