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
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_0FDE();
extern long F_h00_291E();
extern int F_h00_3AE4();
extern int F_h00_34E0();
extern int F_h00_57D2();
extern int F_h00_8A46();
#define WAY_LEFT 1
#define WAY_RIGHT 2
#define WAY_FRONT 4
#define WAY_BACK 8
#define SLIME_PIT 0x40
extern unsigned int G_h01_799E;
extern unsigned int G_h01_799C;
extern struct Sprite G_h01_7194;
extern struct Sprite G_h01_71CA;
extern struct Sprite G_h01_7200;
extern struct Sprite G_h01_7488;
extern struct Sprite G_h01_74BE;

/* The cell from inside: its closed walls, the way out, a carving that tells how near the finish is, or slime on
 * the wall next to a slime pit. The result becomes the background. */
void F_h10_2FA0(cell, has_sound)
char *cell;
char has_sound;
{
    DRAW_BACKGROUND();
    F_h10_320C(cell);
    F_h00_0FDE(2);

    if ((*((unsigned short *)cell) & SLIME_PIT) == SLIME_PIT) {
        F_h00_291E(2, &G_h01_74BE);
        G_h01_74BE.x = 26;
        G_h01_74BE.y = 92;
        F_h00_34E0(&G_h01_74BE);
        FREE_SPRITE(G_h01_74BE);
    }

    if (G_h01_799C < 2) {
        F_h00_291E(9, &G_h01_7200);
        G_h01_7200.x = 104;
        G_h01_7200.y = 8;
        F_h00_34E0(&G_h01_7200);
        FREE_SPRITE(G_h01_7200);
    } else if (G_h01_799C < 4) {
        F_h00_291E(8, &G_h01_71CA);
        G_h01_71CA.x = 104;
        G_h01_71CA.y = 8;
        F_h00_34E0(&G_h01_71CA);
        FREE_SPRITE(G_h01_71CA);
    } else if (G_h01_799C < 6) {
        F_h00_291E(7, &G_h01_7194);
        G_h01_7194.x = 104;
        G_h01_7194.y = 65;
        F_h00_34E0(&G_h01_7194);
        FREE_SPRITE(G_h01_7194);
    }

    if (((*((unsigned short *)(cell - 2)) & SLIME_PIT) == SLIME_PIT && ((G_h01_799E & 7) != 0) &&
         ((cell[1] & WAY_LEFT) != 0)) ||
        ((*((unsigned short *)(cell + 2)) & SLIME_PIT) == SLIME_PIT && ((G_h01_799E & 7) != 7) &&
         (cell[1] & WAY_RIGHT)) ||
        ((*((unsigned short *)(cell - 16)) & SLIME_PIT) == SLIME_PIT && (G_h01_799E > 7) &&
         (cell[1] & WAY_BACK)) ||
        ((*((unsigned short *)(cell + 16)) & SLIME_PIT) == SLIME_PIT && (G_h01_799E < 56) &&
         (cell[1] & WAY_FRONT))) {
        F_h00_291E(1, &G_h01_7488);
        G_h01_7488.x = 87;
        G_h01_7488.y = 14;
        F_h00_34E0(&G_h01_7488);
        if (has_sound != 0)
            F_h00_57D2(77);
        FREE_SPRITE(G_h01_7488);
    } else if (has_sound != 0) {
        F_h10_1F90(G_h01_799C);
    }
    KEEP_SCREEN_AS_BACKGROUND();
}
