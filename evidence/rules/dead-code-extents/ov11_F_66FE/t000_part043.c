extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_8A46();
#define BITTEN 45
#define PART_WIDTH 104
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern int G_h01_8A3E;
extern int G_h01_A45E;
extern long G_h01_A460;
extern int G_h01_94AE;
extern struct ScreenPart G_h01_8A66[13];

/* The jungle is one picture of a tree, 104 pixels wide, side by side. The leaves come on top. When the
 * camera has come to rest, the picture becomes the background things are restored from. */
F_h11_487E(camera_x, x, width, is_background)
int camera_x, x, width, is_background;
{
    int part, last, step, screen_x, done, unused;

    screen_x = x;
    done = 0;
    part = (camera_x + 48) % PART_WIDTH;
    while (done < width) {
        step = (PART_WIDTH - part < width - done) ? (PART_WIDTH - part) : (width - done);
        F_h00_8A46(G_h01_A460, (long)part, 0L, G_h01_46D2, (long)screen_x, 0L,
                  (long)step, 176L, 192L, 255L, 0L);
        done += step;
        screen_x += step;
        part = 0;
    }
    F_h11_55B8();
    part = camera_x / PART_WIDTH;
    last = (camera_x + 320) / PART_WIDTH;
    for (; part <= last; part++) {
        if (G_h01_8A66[part].snake && G_h01_94AE != BITTEN)
            F_h11_645E(G_h01_8A66[part].snake);
    }
    if (is_background) {
        F_h00_8A46(G_h01_46D2, (long)x, 0L, G_h01_46CE, (long)x, 0L,
                  (long)width, 200L, 192L, 255L, 0L);
        G_h01_A45E = G_h01_8A3E;
    }
}
