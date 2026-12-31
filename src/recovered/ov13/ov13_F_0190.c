extern int initialize_office_menu_scene();
extern int switch_display_buffer();
extern int play_sound();
extern int draw_masked_sprite();
extern int Delay();
extern int office_vault_door_sprite;
extern int office_vault_wheel_sprite;
extern char office_vault_wheel_sprite_frame;
extern int office_vault_bolt_sprite;
extern char office_vault_bolt_sprite_frame;

recovered()
{
    int i;

    initialize_office_menu_scene(0,0,0);
    switch_display_buffer();
    initialize_office_menu_scene(0,0,0);
    play_sound(4);
    i=15;
    do {
        draw_masked_sprite(&office_vault_door_sprite);
        draw_masked_sprite(&office_vault_bolt_sprite);
        office_vault_wheel_sprite_frame=i%3;
        draw_masked_sprite(&office_vault_wheel_sprite);
        switch_display_buffer();
        Delay(5L);
        --i;
    } while (i>=3);
    draw_masked_sprite(&office_vault_door_sprite);
    draw_masked_sprite(&office_vault_wheel_sprite);
    office_vault_bolt_sprite_frame=1;
    draw_masked_sprite(&office_vault_bolt_sprite);
    play_sound(35);
    switch_display_buffer();
    Delay(5L);
    play_sound(34);
    initialize_office_menu_scene(0,0,0);
    draw_masked_sprite(&office_vault_door_sprite);
    draw_masked_sprite(&office_vault_wheel_sprite);
    office_vault_bolt_sprite_frame=1;
    draw_masked_sprite(&office_vault_bolt_sprite);
    switch_display_buffer();
    Delay(50L);
    i=1;
    do {
        initialize_office_menu_scene(i,0,0);
        switch_display_buffer();
        Delay(20L);
        ++i;
    } while (i<=3);
}
