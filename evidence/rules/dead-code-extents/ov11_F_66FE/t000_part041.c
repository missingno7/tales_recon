extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_8A46();
struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern struct Rectangle G_h01_34EC[40];

F_h11_4790()
{
    struct Rectangle *rectangle;

    for (rectangle = G_h01_34EC; rectangle - G_h01_34EC < 40; rectangle++)
        if (rectangle->passes) {
            rectangle->passes--;
            if (rectangle->width > 0)
                if (rectangle->height > 0)
                    F_h00_8A46(G_h01_46CE, (long)rectangle->x, (long)rectangle->y,
                              G_h01_46D2, (long)rectangle->x, (long)rectangle->y,
                              (long)rectangle->width, (long)rectangle->height, 192L, 255L, 0L);
        }
}
