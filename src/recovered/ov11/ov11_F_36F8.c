/* Direct reconstruction candidate for ov11_F_36F8. */
struct Object {
    char pad0[46];
    int active;
    int pad1;
    int x;
    int y;
    int old_x;
    int previous_x;
    int old_y;
    int previous_y;
    char pad2[2];
};

struct Controller {
    int x;
    int y;
    char pad[48];
    char state;
};

extern struct Object jg_actor_records[16];
extern struct Controller *jg_coconut_sprite;
extern int jg_camera_x;
extern int draw_masked_sprite();

recovered(index)
int index;
{
    struct Object *object;

    object = &jg_actor_records[index];
    if (object->active) {
        jg_coconut_sprite->x = object->x - jg_camera_x;
        jg_coconut_sprite->y = object->y;
        jg_coconut_sprite->state = 0;
        if (jg_coconut_sprite->x > 0)
            if (jg_coconut_sprite->y < 154)
                draw_masked_sprite(jg_coconut_sprite);
        object->previous_x = object->old_x;
        object->previous_y = object->old_y;
        object->old_x = jg_coconut_sprite->x + jg_camera_x;
        object->old_y = jg_coconut_sprite->y;
    }
}
