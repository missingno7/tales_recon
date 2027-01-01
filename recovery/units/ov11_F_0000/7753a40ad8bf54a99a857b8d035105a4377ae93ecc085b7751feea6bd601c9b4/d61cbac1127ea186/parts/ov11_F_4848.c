struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern struct Rectangle G_h01_34EC[40];

F_h11_4848()
{
    struct Rectangle *rectangle;

    for (rectangle = G_h01_34EC; rectangle - G_h01_34EC < 40; rectangle++)
        rectangle->passes = 0;
}
