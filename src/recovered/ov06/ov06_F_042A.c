struct Rec {
    int f0;
    int f2;
    int f4;
    int f6;
    char rest[46];
};

extern int draw_masked_sprite();
extern int wealth_scale_pan_sprite;
extern int wealth_scale_pan_sprite_y;
extern char wealth_glomgold_portrait_sprite_frame;
extern char wealth_scrooge_portrait_sprite_frame;
extern struct Rec wealth_gold_pile_1_sprite[6];
extern int wealth_rival_top_pile_x;
extern int wealth_rival_top_pile_y;
extern int wealth_player_top_pile_x;
extern int wealth_player_top_pile_y;

recovered(a1, a2, a3, a4, pv, c, n1, n2)
int a1, a2, a3, a4;
long pv;
char c;
int n1, n2;
{
    int i;
    int spare;
    struct Rec *p;
    struct Rec *q;
    int shift;

    shift = 3;
    p = wealth_gold_pile_1_sprite;
    q = wealth_gold_pile_1_sprite;
    draw_masked_sprite(pv);
    wealth_scale_pan_sprite = a1;
    wealth_scale_pan_sprite_y = a2;
    for (i = 0; i <= n1; i++) {
        p->f0 = ((0x70 - (p->f4 << shift)) >> 1) + wealth_scale_pan_sprite;
        p->f2 = wealth_scale_pan_sprite_y - p->f6;
        if (i == 0)
            p->f0 = p->f0 + 8;
        else if (i == 1)
            p->f2 = p->f2 - 14;
        else if (i == 3) {
            p->f0 = p->f0 - 8;
            p->f2 = p->f2 - 13;
        } else if (i == 4)
            p->f2 = p->f2 - 27;
        draw_masked_sprite(p);
        wealth_rival_top_pile_x = p->f0;
        wealth_rival_top_pile_y = p->f2;
        p++;
    }
    if (n1 > -1)
        p--;
    draw_masked_sprite(&wealth_scale_pan_sprite);
    wealth_scale_pan_sprite = a3;
    wealth_scale_pan_sprite_y = a4;
    for (i = 0; i <= n2; i++) {
        q->f0 = ((0x70 - (q->f4 << shift)) >> 1) + wealth_scale_pan_sprite;
        q->f2 = wealth_scale_pan_sprite_y - q->f6;
        if (i == 0)
            q->f0 = q->f0 + 8;
        else if (i == 1)
            q->f2 = q->f2 - 14;
        else if (i == 3) {
            q->f0 = q->f0 - 8;
            q->f2 = q->f2 - 13;
        } else if (i == 4)
            q->f2 = q->f2 - 27;
        draw_masked_sprite(q);
        wealth_player_top_pile_x = q->f0;
        wealth_player_top_pile_y = q->f2;
        q++;
    }
    draw_masked_sprite(&wealth_scale_pan_sprite);
    wealth_glomgold_portrait_sprite_frame = c;
    wealth_scrooge_portrait_sprite_frame = c;
}
