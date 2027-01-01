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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
extern int G_h01_8A3E;

F_h11_4610(animation)
struct Animation *animation;
{
    struct Step *step;
    struct Sprite *sprite;

    step = animation->shown;
    sprite = step->sprite;
    if (animation->draws > 0) {
        sprite->x = animation->x + step->x - G_h01_8A3E;
        sprite->y = animation->y + step->y;
        sprite->frame = (char)step->frame;
        F_h00_34E0(sprite);
        animation->draws--;
        if (animation->draws == 0)
            animation->redrawn_by = 0;
    }
}
