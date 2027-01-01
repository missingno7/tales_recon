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
extern int F_h00_57D2();
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define PLATFORM_ANIMATION 24
#define BIRD_ANIMATION 33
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
extern struct Step G_h01_9C2C[6];
extern struct Step G_h01_9F0C[4];

/* The bird and the platforms start again after their last step. */
F_h11_4474(whose, animation)
int whose;
struct Animation *animation;
{
    if (animation->countdown > 0)
        animation->countdown--;
    else {
        animation->step++;
        if (animation->step < animation->steps && animation->shown)
            animation->shown++;
        switch (whose) {
        case BIRD_ANIMATION:
            if (animation->kind && animation->step >= animation->steps) {
                animation->step = 0;
                animation->steps = 4;
                animation->shown = G_h01_9F0C;
            }
            break;
        case PLATFORM_ANIMATION:
            switch (animation->kind) {
            case PLATFORM_AT_REST:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 1;
                    animation->shown = G_h01_9C2C;
                }
                break;
            case PLATFORM_TILTS:
                if (animation->step >= animation->steps) {
                    animation->step = 0;
                    animation->steps = 6;
                    animation->shown = G_h01_9C2C;
                    F_h00_57D2(94);
                } else if (animation->step == 3)
                    F_h00_57D2(87);
                break;
            }
            break;
        }
        if (animation->step < animation->steps && animation->shown)
            animation->countdown = animation->shown->duration;
    }
}
