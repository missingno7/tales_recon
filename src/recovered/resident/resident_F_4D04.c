struct Level {
    unsigned int u0;
    unsigned int w2;
    char *p4;
};

struct Cell {
    unsigned int u0;
    char *p2;
};

extern struct Level *audio_sample_descriptor_table[1];
extern unsigned char *scene_sample_record_lists[1];
extern unsigned char scene_sample_archive_indices[1];
extern char *dt1_sample_archive[1];
extern char *arc_file;
extern struct Cell *scene_sample_blocks[1];
extern unsigned int arc_record_kind;
extern long scene_sample_size_total;
extern char active_scene_sample_set;
extern int arc_read_index();
extern long LoadIT();
extern int build_sample_octaves();

recovered(n)
unsigned int n;
{
    int i, v, w, k;
    long tmp_a;
    struct Level *pt;
    struct Level tmp_b;
    char *saved;

    w = 0;
    scene_sample_size_total = k = 0;
    saved = arc_file;
    arc_file = dt1_sample_archive[scene_sample_archive_indices[n]];
    arc_read_index(arc_file);
    for (i = 0; scene_sample_record_lists[n][i] != 0xff; i++) {
        v = scene_sample_record_lists[n][i];
        scene_sample_blocks[i] = 0;
        if (!(scene_sample_blocks[i] = LoadIT(v, 0L))) {
            arc_file = saved;
            return 0;
        }
        if (arc_record_kind == 6) {
            build_sample_octaves(k++ + 11, scene_sample_blocks[i]->p2);
        } else {
            pt = audio_sample_descriptor_table[i + 57];
            pt->w2 = scene_sample_blocks[i]->u0 >> 1;
            pt->p4 = scene_sample_blocks[i]->p2;
        }
        scene_sample_size_total += scene_sample_blocks[i]->u0;
    }
    active_scene_sample_set = n;
    switch (n) {
    case 0:
        break;
    default:
        break;
    }
    arc_file = saved;
    if (arc_file)
        arc_read_index(arc_file);
}
