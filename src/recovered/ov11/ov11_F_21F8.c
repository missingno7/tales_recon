struct LongSlot { long value; long pad[3]; };

extern struct LongSlot jg_bird_steps[4];
extern long jg_bird_sprite;
extern int G_h01_9F10;
extern int G_h01_9F20;
extern int G_h01_9F30;
extern int G_h01_9F40;
extern int jg_bird_wait_ticks;
extern int jg_bird_x;
extern int jg_bird_y;
extern int jg_bird_state;
extern char difficulty_level;

recovered()
{
    int i;

    for (i = 0; i < 4; i++)
        jg_bird_steps[i].value = jg_bird_sprite;
    G_h01_9F10 = 0;
    G_h01_9F20 = 1;
    G_h01_9F30 = 2;
    G_h01_9F40 = 1;
    jg_bird_state = 0;
    jg_bird_x = 0;
    jg_bird_y = 0;
    switch (difficulty_level) {
    case 0: jg_bird_wait_ticks = 350; break;
    case 1: jg_bird_wait_ticks = 200; break;
    case 2: jg_bird_wait_ticks = 100; break;
    }
}
