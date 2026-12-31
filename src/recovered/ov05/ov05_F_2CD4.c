/* Worker haiku-fn-ov05_F_2CD4: structured candidate for ov05_F_2CD4 (v8). */
struct Lookup { int index; int f2; };
struct Rec { unsigned char id; char a1; int x; int y; char b6; char b7; int w8; char b10; char b11; char type; char d; };
struct Pos { int x; int y; };
struct Ent { int x; int y; char rest[50]; };
extern struct Lookup plane_course_segment_objects[16];
extern struct Rec plane_object_records[16];
extern struct Pos flight_shed_1_sprite;
extern struct Pos flight_shed_2_sprite;
extern struct Ent flight_cloud_sprites[2];
extern struct Ent flight_storm_cloud_sprites[2];
extern struct Pos flight_small_lightning_sprite;
extern struct Pos flight_large_lightning_sprite;
extern struct Pos flight_barn_sprite;
extern struct Pos flight_wind_sock_sprite;
extern char flight_wind_sock_sprite_frame;
extern float plane_screen_x;
extern int plane_collision_top;
extern int plane_collision_left;
extern int plane_collision_right;
extern int plane_barn_roof_y;
extern int plane_barn_left;
extern int plane_barn_right;
extern int plane_reward_contact_pending;
extern int plane_reward_already_collected;
extern int draw_masked_sprite();
extern int play_sound();
extern unsigned int next_random_number();

recovered(arg)
int arg;
{
    int aux;
    char idx;
    int dxv;
    unsigned int r;
    struct Rec *p;

    if (plane_course_segment_objects[arg].index == -1)
        return;
    p = &plane_object_records[plane_course_segment_objects[arg].index];
    while (p->id == arg) {
        switch (p->type) {
        case 33:
            idx = p->d;
            flight_cloud_sprites[idx].x = p->x;
            flight_cloud_sprites[idx].y = p->y;
            draw_masked_sprite(&flight_cloud_sprites[idx]);
            break;
        case 40:
            idx = p->d;
            flight_storm_cloud_sprites[idx].x = p->x;
            flight_storm_cloud_sprites[idx].y = p->y;
            draw_masked_sprite(&flight_storm_cloud_sprites[idx]);
            break;
        case 26:
            flight_shed_1_sprite.x = p->x;
            flight_shed_1_sprite.y = p->y;
            draw_masked_sprite(&flight_shed_1_sprite);
            break;
        case 27:
            flight_shed_2_sprite.x = p->x;
            flight_shed_2_sprite.y = p->y;
            draw_masked_sprite(&flight_shed_2_sprite);
            break;
        case 58:
            if (arg == 0)
                flight_wind_sock_sprite.x = p->x + 17;
            else
                flight_wind_sock_sprite.x = p->x + 62;
            flight_wind_sock_sprite.y = p->y;
            if (p->b6++ != 0) {
                p->b6 = 0;
            } else {
                flight_wind_sock_sprite_frame = p->d;
                p->d = p->d + 1;
            }
            if (p->d > 2)
                p->d = next_random_number() % 3;
            draw_masked_sprite(&flight_wind_sock_sprite);
            break;
        case 42:
            r = next_random_number() % 100;
            dxv = (int)(plane_screen_x - (float)p->x);
            if (p->d == 0 && p[1].d == 0 && r < 10 && dxv > -96 && dxv < 96) {
                play_sound(54);
                p->d = p->d + 1;
            } else if (p->d <= 1 && p->d != 0) {
                p->d = p->d + 1;
                flight_small_lightning_sprite.x = p->x;
                flight_small_lightning_sprite.y = p->y;
                draw_masked_sprite(&flight_small_lightning_sprite);
            }
            break;
        case 43:
            if ((p - 1)->d > 1) {
                (p - 1)->d = 0;
                p->d = p->d + 1;
                flight_large_lightning_sprite.x = p->x;
                flight_large_lightning_sprite.y = p->y;
                draw_masked_sprite(&flight_large_lightning_sprite);
            } else if (p->d > 0 && p->d < 2) {
                p->d = p->d + 1;
                flight_large_lightning_sprite.x = p->x;
                flight_large_lightning_sprite.y = p->y;
                draw_masked_sprite(&flight_large_lightning_sprite);
                if (p->d == 2)
                    p->d = 0;
            }
            break;
        case 49:
            plane_barn_left = p->x;
            plane_barn_right = p->x + p->w8;
            plane_barn_roof_y = p->y + 16;
            if (plane_collision_top > plane_barn_roof_y + 16 && plane_collision_left > plane_barn_left
                && plane_collision_right < plane_barn_right) {
                plane_reward_contact_pending = 1;
            } else {
                plane_reward_contact_pending = 0;
                plane_reward_already_collected = 0;
            }
            flight_barn_sprite.x = p->x;
            flight_barn_sprite.y = p->y;
            draw_masked_sprite(&flight_barn_sprite);
            break;
        default:
            break;
        }
        p++;
    }
}
