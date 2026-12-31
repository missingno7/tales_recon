struct AnimRecord {
    char prefix[22];
    int animation;
    int flags;
    int x;
    int y;
    int row;
    int column;
    int value;
    int extra;
    int tail;
};

extern struct AnimRecord jg_scenery_object_records[1];
extern long jg_twig_sprite;
extern char G_h01_9C8C[1];
extern char G_h01_9CBC[1];
extern char G_h01_9C92[1];
extern char G_h01_9CC2[1];
extern int G_h01_9C90;
extern int G_h01_9CA0;
extern int G_h01_9CB0;
extern int G_h01_9CC0;
extern int G_h01_9CD0;
extern int G_h01_9CE0;
extern char G_h01_9CEC[1];
extern int G_h01_9CF0;
extern int G_h01_9D00;
extern int G_h01_9D10;
extern int G_h01_9D20;
extern int jg_twig_first_chance;
extern int jg_twig_second_chance;
extern int jg_twig_period;
extern int jg_twig_countdown;
extern char difficulty_level;
extern int jg_set_p_section_object_state();
extern int jg_start_animation_sequence();

recovered()
{
    struct AnimRecord *record;
    int i;

    for (i=0;i<3;i++) {
        *((long *)(G_h01_9C8C+((long)i*16)))=jg_twig_sprite;
        *((long *)(G_h01_9CBC+((long)i*16)))=jg_twig_sprite;
        *((int *)(G_h01_9C92+((long)i*16)))=1;
        *((int *)(G_h01_9CC2+((long)i*16)))=1;
    }
    G_h01_9C90=6;
    G_h01_9CA0=7;
    G_h01_9CB0=6;
    G_h01_9CC0=2;
    G_h01_9CD0=3;
    G_h01_9CE0=2;
    for (i=0;i<4;i++)
        *((long *)(G_h01_9CEC+((long)i*16)))=jg_twig_sprite;
    G_h01_9CF0=0;
    G_h01_9D00=1;
    G_h01_9D10=4;
    G_h01_9D20=5;
    for (i=0;i<5;i++) {
        record=&jg_scenery_object_records[i];
        record->x=record->row*53;
        record->y=record->column*32+32;
        record->animation=14;
        jg_set_p_section_object_state(i,5);
        jg_start_animation_sequence(11,record,14,record->x,record->y);
    }
    switch (difficulty_level) {
    case 0:
        jg_twig_first_chance=80;
        jg_twig_second_chance=75;
        jg_twig_period=20;
        break;
    case 1:
        jg_twig_first_chance=70;
        jg_twig_second_chance=85;
        jg_twig_period=20;
        break;
    case 2:
        jg_twig_first_chance=60;
        jg_twig_second_chance=90;
        jg_twig_period=10;
        break;
    }
    jg_twig_countdown=jg_twig_period*3;
}
