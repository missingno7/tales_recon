/* Direct reconstruction candidate for ov11_F_1372. */
struct Target { int x; int y; };
extern int G_h01_94C2;
extern int G_h01_94C4;
extern int G_h01_94C6;
extern int G_h01_94C8;
extern long G_h01_94CA;
extern long G_h01_94CE;
extern int jg_player_faces_right;
extern int jg_player_x;
extern int jg_player_y;
extern struct Target *G_h01_94DA;
extern int jg_player_state;
extern int jg_camera_x;
extern int draw_masked_sprite();

recovered()
{
    long unused;

    G_h01_94C2 = G_h01_94C6;
    G_h01_94C4 = G_h01_94C8;
    G_h01_94CE = G_h01_94CA;
    G_h01_94C6 = jg_player_x - (jg_player_faces_right ? 16 : 0);
    G_h01_94C8 = jg_player_y;
    G_h01_94CA = G_h01_94DA;
    G_h01_94DA->x = G_h01_94C6 - jg_camera_x;
    G_h01_94DA->y = jg_player_y + 1;
    if (jg_player_state != 45)
        draw_masked_sprite(G_h01_94DA);
}
