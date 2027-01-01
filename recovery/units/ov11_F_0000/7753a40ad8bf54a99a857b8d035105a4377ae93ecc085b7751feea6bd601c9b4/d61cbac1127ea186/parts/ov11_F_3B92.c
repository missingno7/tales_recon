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
#define OF_MONKEY_BACKGROUND 7
#define HIPPO 18
#define WATER_RING 17
#define HIPPO_DISTANCE 128
#define LOW_BYTE(value) (((unsigned char *)&value)[1] + 0)
struct Hippo {
    int unused;
    int y;
    int is_there, kind;
    int width, height;
    int depth, depths;
    int movement;
    int restlessness;
    int x, previous_x, drawn_y, previous_y;
    int draws, redrawn_by;
};
extern int G_h01_8A3E;
extern int G_h01_7A92;
extern struct Hippo G_h01_A15E[24];
extern int G_h01_A152;
extern int G_h01_A158;
extern int G_h01_A154;
extern struct Sprite *G_h01_9F66;
extern struct Sprite *G_h01_9F8A;

F_h11_3B92()
{
    int screen;
    int first;
    int i;
    int x;
    int y;
    struct Hippo *hippo;
    int hippo_x;
    int hippo_y;

    screen = G_h01_8A3E / HIPPO_DISTANCE;
    first = (G_h01_A158 + screen) % G_h01_A152;
    for (i = 0; i < 4; ++i) {
        hippo = &G_h01_A15E[(first + i) % G_h01_A152];
        if (hippo->is_there == 1) {
            hippo_x = (screen + i - 1) * HIPPO_DISTANCE + G_h01_A154;
            hippo_y = hippo->y;
            if (G_h01_7A92 && F_h11_37A0(G_h01_7A92, &x, &y) &&
                F_h11_25F8(hippo_x, hippo_y - hippo->height, x, y,
                                       hippo->width + hippo_x, hippo->height + hippo_y))
                F_h11_40E0((first + i) % G_h01_A152, OF_MONKEY_BACKGROUND);
            if (hippo->draws > 0 && hippo->depth < hippo->depths) {
                switch (hippo->kind) {
                case HIPPO:
                    G_h01_9F66->frame = LOW_BYTE(hippo->depth);
                    G_h01_9F66->x = hippo_x - G_h01_8A3E;
                    G_h01_9F66->y = hippo_y;
                    if (G_h01_9F66->x < 320)
                        F_h00_34E0(G_h01_9F66);
                    break;
                case WATER_RING:
                    G_h01_9F8A->frame = LOW_BYTE(hippo->depth);
                    G_h01_9F8A->x = hippo_x - G_h01_8A3E;
                    G_h01_9F8A->y = hippo_y;
                    if (G_h01_9F8A->x < 320)
                        F_h00_34E0(G_h01_9F8A);
                    break;
                }
                --hippo->draws;
                if (hippo->draws == 0)
                    hippo->redrawn_by = 0;
            }
            hippo->previous_x = hippo->x;
            hippo->previous_y = hippo->drawn_y;
            hippo->x = hippo_x;
            hippo->drawn_y = hippo_y;
        }
    }
}
