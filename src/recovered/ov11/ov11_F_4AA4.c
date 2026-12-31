struct Destination { char pad[52]; char value; };
struct Source {
    struct Destination *destination;
    char pad0;
    char value;
    int delay;
    char pad1[4];
    int x;
    int y;
};

extern int jg_player_x;
extern int jg_player_y;
extern struct Destination *jg_player_sprite;
extern int jg_player_step_index;
extern int jg_player_step_last;
extern int jg_player_step_duration;
extern struct Source *jg_player_step;

recovered()
{
    if (jg_player_step_duration > 0) {
        jg_player_step_duration--;
    } else {
        jg_player_step_index++;
        if (jg_player_step_index < jg_player_step_last)
            if (jg_player_step != 0) {
                jg_player_step++;
                jg_player_x += jg_player_step->x;
                jg_player_y += jg_player_step->y;
                jg_player_sprite = jg_player_step->destination;
                jg_player_sprite->value = jg_player_step->value;
                jg_player_step_duration = jg_player_step->delay;
            }
    }
}
