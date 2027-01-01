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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
extern int G_h01_94BE;
extern int G_h01_94C0;
extern struct Sprite *G_h01_94DA;
extern struct Step *G_h01_94E8;
extern int G_h01_94DE;
extern int G_h01_94E0;
extern int G_h01_94E4;

F_h11_4AA4()
{
    if (G_h01_94E4 > 0) {
        G_h01_94E4--;
    } else {
        G_h01_94DE++;
        if (G_h01_94DE < G_h01_94E0)
            if (G_h01_94E8 != 0) {
                G_h01_94E8++;
                G_h01_94BE += G_h01_94E8->x;
                G_h01_94C0 += G_h01_94E8->y;
                G_h01_94DA = G_h01_94E8->sprite;
                G_h01_94DA->frame = (char)G_h01_94E8->frame;
                G_h01_94E4 = G_h01_94E8->duration;
            }
    }
}
