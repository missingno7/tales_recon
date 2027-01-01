/* Candidate v1 for resident_F_2F24: walks a BPTR-linked list reached from the
   absolute data word dos_library_base. BPTR values are converted with a left shift by
   two. Callees use their mechanical F_h00 names. */
struct Mid { char pad0[24]; long head; };
struct Top { char pad0[34]; struct Mid *mid; };
struct Head { char pad0[4]; long first; };
struct Node { long next; long kind; long flag; char pad12[28]; long name; };
struct Rec { char pad0[8]; char field_8; char field_9; char *field_a; };

extern struct Top *dos_library_base;
extern int Forbid();
extern int Permit();
extern int movmem();
extern int counted_string_to_c_string();
extern long create_named_list_node();
extern int AddTail();

recovered(x)
long x;
{
    struct Mid *mid;
    struct Head *head;
    char *name;
    char buf[32];
    register struct Node *node;
    register struct Rec *rec;

    mid = dos_library_base->mid;
    head = (struct Head *)(mid->head << 2);
    Forbid();
    for (node = (struct Node *)(head->first << 2); ((long)node << 2) != 0L;
         node = (struct Node *)(node->next << 2)) {
        if (node->kind == 2 || node->kind == 1) {
            if (node->flag != 0 && (node->name << 2) != 0L) {
                name = (char *)(node->name << 2);
                movmem(name, buf, *name + 1);
                counted_string_to_c_string(buf);
                if ((rec = (struct Rec *)create_named_list_node(buf, 0, 0)) != 0)
                    AddTail(x, rec);
            }
        }
    }
    Permit();
}
