extern long next_random_number();
extern int free_scene_sample_set();
extern int request_disk();
extern int load_scene_sample_set();
extern int load_scene_graphic();
extern int play_sound();
extern int arc_read_index();
extern int wait_for_fire_input();
extern long arc_file;

recovered(a)
int a;
{
    int value;

    if (a) {
        value=(unsigned)next_random_number()%3;
        free_scene_sample_set();
        request_disk(2);
        switch (value) {
        case 0:
            load_scene_sample_set(9);
            break;
        case 2:
            load_scene_sample_set(17);
            break;
        case 3:
            load_scene_sample_set(18);
            break;
        }
        load_scene_graphic(12);
        play_sound(119);
        request_disk(1);
        arc_read_index(arc_file);
    } else {
        value=(next_random_number()&1) ? 15 : 16;
        free_scene_sample_set();
        request_disk(2);
        load_scene_sample_set(value);
        load_scene_graphic(11);
        play_sound(119);
        request_disk(1);
        arc_read_index(arc_file);
    }
    wait_for_fire_input(100);
}
