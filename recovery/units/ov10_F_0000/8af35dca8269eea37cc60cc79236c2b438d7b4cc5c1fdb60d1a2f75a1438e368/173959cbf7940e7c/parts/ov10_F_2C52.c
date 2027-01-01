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
#define WAY_LEFT 1
#define WAY_BACK 8
#define ROW 8
#define PARTY_STANDS 17
#define LOOKS_LEFT 2
#define LOOKS_FRONT 3
#define LOOKS_RIGHT 4
#define LOOKS_BACK 5
extern int G_h01_4356[64];
extern unsigned int G_h01_799E;
extern unsigned int G_h01_79A0;
extern struct Sprite G_h01_7344;
extern struct Sprite G_h01_737A;
extern struct Sprite G_h01_73B0;
extern struct Sprite G_h01_73E6;

/* Nobody calls this. It would turn the party to the cell the mummy is in. */
F_h10_2C52()
{
    if (G_h01_799E - ROW == G_h01_79A0 && ((char)G_h01_4356[G_h01_799E] & WAY_BACK))
        F_h10_2634(&G_h01_73E6, PARTY_STANDS, LOOKS_BACK);
    else if (G_h01_799E - 1 == G_h01_79A0 && ((char)G_h01_4356[G_h01_799E] & WAY_LEFT))
        F_h10_2634(&G_h01_7344, PARTY_STANDS, LOOKS_LEFT);
    else if (G_h01_799E - ROW == G_h01_79A0)
        F_h10_2634(&G_h01_73B0, PARTY_STANDS, LOOKS_RIGHT);
    else
        F_h10_2634(&G_h01_737A, PARTY_STANDS, LOOKS_FRONT);
}
