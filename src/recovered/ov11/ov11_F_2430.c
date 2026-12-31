extern int G_h01_9FB6;
extern int jg_bird_erase_x;
extern int jg_bird_erase_y;
extern int jg_queue_background_restore_rectangle();
extern int jg_set_entity_region_state();

recovered(a)
int a;
{
    G_h01_9FB6 = 2;
    if (a == 12)
        jg_queue_background_restore_rectangle(jg_bird_erase_x, jg_bird_erase_y, 40, 32, 33);
    jg_set_entity_region_state(12, jg_bird_erase_x, jg_bird_erase_y, 40, 32);
}
