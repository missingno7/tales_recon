#define PLAY_HEIGHT 176
struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
extern int G_h01_8A3E;
extern int G_h01_8A3C;
extern struct Rectangle G_h01_34EC[40];

/* Each thing has its own place in the queue, so a later rectangle of the same thing replaces an earlier
 * one. A rectangle over the right edge is cut 8 pixels too late. */
F_h11_4696(x, y, width, height, place)
int x;
int y;
int width;
int height;
int place;
{
    struct Rectangle *rectangle;

    rectangle = &G_h01_34EC[place];
    if (G_h01_8A3C < 2) {
        x -= G_h01_8A3E;
        if (x < 0) {
            width += x;
            if (width <= 0)
                return;
            x = 0;
        } else {
            if (x >= 320)
                return;
            if (x + width > 320)
                width = 320 - x + 8;
        }
        if (y < 0) {
            height += y;
            if (height <= 0)
                return;
            y = 0;
        } else {
            if (y > PLAY_HEIGHT)
                return;
            if (y + height > PLAY_HEIGHT)
                height = PLAY_HEIGHT - y;
        }
        if (height <= 0)
            return;
        if (width <= 0)
            return;
        rectangle->passes = 2;
        rectangle->x = x;
        rectangle->y = y;
        rectangle->width = width;
        rectangle->height = height;
        rectangle->place = place;
    }
}
