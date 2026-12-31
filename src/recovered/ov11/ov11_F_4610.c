/* Direct reconstruction candidate for ov11_F_4610. */
struct Target {
    int x;
    int y;
    char pad[48];
    char state;
};

struct Holder {
    struct Target *target;
    char pad0;
    char state;
    char pad1[6];
    int x;
    int y;
};

struct Motion {
    int x;
    int y;
    char pad[8];
    int remaining;
    int active;
    struct Holder *holder;
};

extern int jg_camera_x;
extern int draw_masked_sprite();

recovered(motion)
struct Motion *motion;
{
    struct Holder *holder;
    struct Target *target;

    holder = motion->holder;
    target = holder->target;
    if (motion->remaining > 0) {
        target->x = motion->x + holder->x - jg_camera_x;
        target->y = motion->y + holder->y;
        target->state = holder->state;
        draw_masked_sprite(target);
        motion->remaining--;
        if (motion->remaining == 0)
            motion->active = 0;
    }
}
