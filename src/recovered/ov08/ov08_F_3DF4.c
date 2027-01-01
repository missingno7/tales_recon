extern char mountain_sprite_slots[1];
extern int request_disk();
extern int LoadIT();

recovered()
{
    int i;

    request_disk(2);
    for (i = 1; i < 11; ++i) {
        switch (i) {
        case 1: LoadIT(5, mountain_sprite_slots + (long)i * 54); break;
        case 2: LoadIT(6, mountain_sprite_slots + (long)i * 54); break;
        case 3: LoadIT(7, mountain_sprite_slots + (long)i * 54); break;
        case 4: LoadIT(8, mountain_sprite_slots + (long)i * 54); break;
        case 5: LoadIT(9, mountain_sprite_slots + (long)i * 54); break;
        case 6: LoadIT(10, mountain_sprite_slots + (long)i * 54); break;
        case 7: LoadIT(11, mountain_sprite_slots + (long)i * 54); break;
        case 8: LoadIT(13, mountain_sprite_slots + (long)i * 54); break;
        case 9: LoadIT(14, mountain_sprite_slots + (long)i * 54); break;
        case 10: LoadIT(15, mountain_sprite_slots + (long)i * 54); break;
        }
    }
}