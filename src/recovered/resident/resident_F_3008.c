/* Candidate v1 for resident_F_3008: walks a list whose head pair lives in a
   local ring structure initialised by two callees, then calls the 7AC0 stub
   per entry until a hit is recorded. Callees use their mechanical F_h00 names. */
extern int NewList();
extern int collect_mounted_volume_names();
extern int strcmp();
extern int free_named_node_list();

struct Entry {
    struct Entry *next;
    char pad4[6];
    long data;
};

struct Ring {
    struct Entry *head;
    long mid;
    struct Entry *last;
    short tail;
};

recovered(x)
long x;
{
    struct Ring s;
    struct Entry *p;
    unsigned char done;

    done = 0;
    NewList(&s);
    collect_mounted_volume_names(&s);
    if (s.last != (struct Entry *)&s) {
        for (p = s.head; p->next != 0 && !done; p = p->next) {
            if (!strcmp(p->data, x))
                done = 1;
        }
    }
    free_named_node_list(&s);
    return done;
}
