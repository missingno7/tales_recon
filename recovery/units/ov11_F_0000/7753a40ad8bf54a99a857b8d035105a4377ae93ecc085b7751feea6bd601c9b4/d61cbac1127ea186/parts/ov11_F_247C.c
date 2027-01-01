#define PART_WIDTH 104
#define X_OF(place) ((int *)&place)[0]
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern struct ScreenPart G_h01_8A66[13];

/* Everything in the parts a moving thing covered has to be drawn again. The callers pass y and a height
 * too: this function takes x and y as one long and uses only the x. */
F_h11_247C(who, place, width)
int who, width;
long place;
{
    struct ScreenPart *part, *last;

    if (X_OF(place) < 0)
        X_OF(place) = 0;
    part = &G_h01_8A66[X_OF(place) / PART_WIDTH];
    last = &G_h01_8A66[(X_OF(place) + width) / PART_WIDTH];
    for (; part <= last; part++) {
        if (part->platform)
            F_h11_5C42(part->platform, who);
        if (part->twig)
            F_h11_54F8(part->twig, who);
        if (part->monkey)
            F_h11_2E26(part->monkey, who);
        if (part->snake)
            F_h11_66FE(part->snake, who);
        if (part->treasure)
            F_h11_717A(part->treasure, who);
    }
}
