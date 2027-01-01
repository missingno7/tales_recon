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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
extern int G_h01_9FCC;
extern int G_h01_9F4C;
extern int G_h01_9FC0;
extern int G_h01_9FC2;
extern struct Sprite *G_h01_9F9E;
extern struct Step G_h01_9F0C[4];

/* The bird comes when the player stands still too long. */
F_h11_21F8()
{
    int i;

    for (i = 0; i < 4; i++)
        G_h01_9F0C[i].sprite = G_h01_9F9E;
    G_h01_9F0C[0].frame = 0;
    G_h01_9F0C[1].frame = 1;
    G_h01_9F0C[2].frame = 2;
    G_h01_9F0C[3].frame = 1;
    G_h01_9FCC = 0;
    G_h01_9FC0 = 0;
    G_h01_9FC2 = 0;
    switch (G_h01_46E0) {
    case 0:
        G_h01_9F4C = 350;
        break;
    case 1:
        G_h01_9F4C = 200;
        break;
    case 2:
        G_h01_9F4C = 100;
        break;
    }
}
