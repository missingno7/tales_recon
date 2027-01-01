extern int F_h00_3674();
extern int F_h00_704E();
#define NEXT_LINE(line) line = F_h00_75D8(line, '\n') + 1
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
extern struct ScreenPart G_h01_8A66[13];
extern long F_h00_75D8();

/* "L": what stands in each part of the world. */
F_h11_20F2(text)
char *text;
{
    char *line;
    int rows;
    struct ScreenPart *part;

    line = F_h00_75D8(text, 'L');
    if (F_h00_704E(line, "L %d", &rows) < 1)
        F_h00_3674(55);
    NEXT_LINE(line);
    for (part = G_h01_8A66; part - G_h01_8A66 < rows; part++) {
        if (F_h00_704E(line, "%*d %d %d %d %d %d %d %d\n",
                   &part->platform, &part->twig, &part->vine,
                   &part->second_vine, &part->snake, &part->monkey,
                   &part->treasure) != 7)
            goto bad_row;
        NEXT_LINE(line);
        goto next_row;
    bad_row:
        F_h00_3674(67);
    next_row:
        ;
    }
}
