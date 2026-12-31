/* Candidate for resident_F_04FE: structure follows the ov04_F_0104 sibling. */
extern long arc_file;
extern unsigned int next_random_number();
extern int request_disk();
extern long Open();
extern int arc_read_index();
extern long LoadIT();
extern long copy_text_line();
extern int draw_text();
extern int free_text_block();
extern int Close();

recovered(a)
int a;
{
    long saved;
    long found;
    char buf[61];
    long state;
    unsigned int i;

    i = next_random_number() & 3;
    a = a * 4 + i;
    saved = arc_file;
    request_disk(2);
    arc_file = Open("DT2:clues.arc", 1005L);
    arc_read_index(arc_file);
    found = 0;
    found = LoadIT(a, found);
    state = *(long *)((char *)found + 2);
    for (i = 0; i <= 61; i++)
        buf[i] = 0;
    state = copy_text_line(state, buf);
    draw_text(20, 40, buf, 7, 0);
    state = copy_text_line(state, buf);
    draw_text(20, 52, buf, 7, 0);
    state = copy_text_line(state, buf);
    draw_text(20, 64, buf, 7, 0);
    free_text_block(found);
    Close(arc_file);
    arc_file = saved;
    arc_read_index(arc_file);
}
