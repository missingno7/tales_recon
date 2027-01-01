#define NO_SOUND 0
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
extern int F_h00_86A8();
#define MONKEY_CLIMBS_UP 11
#define MONKEY_CLIMBS_DOWN 12
#define MONKEY_WAITS 13
#define MONKEY_THROWS 15
#define MONKEY_IS_ABOVE 16
#define MONKEY_THROWS_DOWN 17
#define MONKEY_LAUGHS 18
#define PLATFORM_AT_REST 1
#define PLATFORM_TILTS 3
#define TWIG_AT_REST 14
#define TWIG_BENT 18
#define TWIG_SNAPS 19
#define SNAKE_WAITS 20
#define SNAKE_BITES 45
#define OF_MONKEY 2
#define OF_SNAKE 8
#define TWIG_ANIMATION 11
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
extern struct Step G_h01_9CBC[3];
extern struct Step G_h01_9CEC[4];
extern struct Step G_h01_9EAC[6];
extern struct Step G_h01_9D2C[2];
extern struct Step G_h01_9D3C[1];
extern struct Step G_h01_9D4C[2];
extern struct Step G_h01_9D6C[3];
extern struct Step G_h01_9D9C[12];
extern struct Step G_h01_9E5C[5];

/* A monkey that is away has no steps: the record keeps what the animation before it left. */
F_h11_41F6(whose, animation, kind, x, y)
int whose;
struct Animation *animation;
int kind;
int x;
int y;
{
    animation->step = 0;
    animation->kind = kind;
    animation->x = x;
    animation->y = y;
    switch (whose) {
    case BIRD_ANIMATION:
        animation->shown = G_h01_9F0C;
        animation->steps = 4;
        F_h00_57D2(89);
        break;
    case PLATFORM_ANIMATION:
        switch (kind) {
        case PLATFORM_AT_REST:
            animation->steps = 1;
            animation->shown = G_h01_9C2C;
            break;
        case PLATFORM_TILTS:
            animation->steps = 6;
            animation->shown = G_h01_9C2C;
            break;
        }
        break;
    case TWIG_ANIMATION:
        switch (kind) {
        case TWIG_AT_REST:
            animation->steps = 0;
            animation->shown = G_h01_9CEC;
            break;
        case TWIG_BENT:
            animation->steps = 0;
            animation->shown = &G_h01_9CEC[1];
            break;
        case TWIG_SNAPS:
            animation->steps = 3;
            animation->shown = G_h01_9CBC;
            break;
        }
        break;
    case OF_SNAKE:
        switch (kind) {
        case SNAKE_WAITS:
            animation->steps = 1;
            animation->shown = G_h01_9EAC;
            break;
        case SNAKE_BITES:
            animation->steps = 5;
            animation->shown = &G_h01_9EAC[1];
            break;
        }
        break;
    case OF_MONKEY:
        switch (kind) {
        case MONKEY_CLIMBS_DOWN:
            animation->steps = 2;
            animation->shown = G_h01_9D4C;
            break;
        case MONKEY_CLIMBS_UP:
            animation->steps = 2;
            animation->shown = G_h01_9D2C;
            break;
        case MONKEY_THROWS:
            animation->steps = 3;
            animation->shown = G_h01_9D6C;
            break;
        case MONKEY_WAITS:
            animation->steps = 0;
            animation->shown = G_h01_9D3C;
            break;
        case MONKEY_LAUGHS:
            animation->steps = 12;
            animation->shown = G_h01_9D9C;
            F_h00_57D2(NO_SOUND);
            F_h00_86A8(5L);
            F_h00_57D2(97);
            break;
        case MONKEY_THROWS_DOWN:
            animation->steps = 5;
            animation->shown = G_h01_9E5C;
            break;
        case MONKEY_IS_ABOVE:
            animation->steps = 0;
            animation->shown = G_h01_9E5C;
            break;
        }
        break;
    }
    animation->countdown = animation->shown->duration;
}
