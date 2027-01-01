extern long Read();
extern short arc_unused_word;

recovered(fh, buf)
long fh;
char *buf;
{
    char *p;
    char c;

    Read(fh, buf, 2L);
    arc_unused_word = *(short *)buf;
    p = buf;
    c = *p;
    *p = p[1];
    p[1] = c;
    arc_unused_word = *(short *)buf;
}
