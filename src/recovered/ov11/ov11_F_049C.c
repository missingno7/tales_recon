/* Direct reconstruction candidate for ov11_F_049C. */
extern long jg_nephew_narrow_sprite;
extern long jg_nephew_wide_sprite;
extern long jg_nephew_action_sprite;
extern long jg_foliage_sprite;
extern long jg_platform_sprite;
extern long jg_hippo_sprite;
extern long jg_monkey_sprite;
extern long jg_coconut_sprite;
extern long jg_treasure_sprite;
extern long jg_snake_sprite;
extern long jg_twig_sprite;
extern long jg_water_effect_sprite;
extern long jg_splash_sprite;
extern long jg_life_cap_sprite;
extern long jg_day_calendar_sprite;
extern long jg_money_panel_sprite;
extern long jg_bird_sprite;
extern long jg_diamond_sprite;
extern int free_archive_bitmap();

recovered()
{
    free_archive_bitmap(jg_splash_sprite);
    free_archive_bitmap(jg_nephew_narrow_sprite);
    free_archive_bitmap(jg_nephew_wide_sprite);
    free_archive_bitmap(jg_nephew_action_sprite);
    free_archive_bitmap(jg_foliage_sprite);
    free_archive_bitmap(jg_platform_sprite);
    free_archive_bitmap(jg_hippo_sprite);
    free_archive_bitmap(jg_monkey_sprite);
    free_archive_bitmap(jg_twig_sprite);
    free_archive_bitmap(jg_snake_sprite);
    free_archive_bitmap(jg_coconut_sprite);
    free_archive_bitmap(jg_treasure_sprite);
    free_archive_bitmap(jg_water_effect_sprite);
    free_archive_bitmap(jg_life_cap_sprite);
    free_archive_bitmap(jg_day_calendar_sprite);
    free_archive_bitmap(jg_money_panel_sprite);
    free_archive_bitmap(jg_bird_sprite);
    free_archive_bitmap(jg_diamond_sprite);
}
