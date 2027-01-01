extern int mountain_shown_bitmap;
extern int mountain_shown_player_state[16];
extern int mountain_full_screen_restore_countdown;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int BltBitMap();
extern int restore_mountain_player_background();
extern int restore_mountain_things_background();

recovered(P)
int P;
{
    int x;

    if (mountain_shown_player_state[mountain_shown_bitmap] == 5 || mountain_shown_player_state[mountain_shown_bitmap] == 6 || mountain_full_screen_restore_countdown > 0) {
        BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L, 320L, 168L, 192L, 255L, 0L);
        mountain_full_screen_restore_countdown--;
    } else {
        restore_mountain_player_background();
        restore_mountain_things_background(P);
    }
}
