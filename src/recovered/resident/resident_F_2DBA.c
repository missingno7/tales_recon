extern long Read();
extern long arc_unused_long;

long recovered(fh, buf)
long fh;
char *buf;
{
    char *p;
    char c;

    Read(fh, buf, 4L);
    arc_unused_long = *(long *)buf;
    p = buf;
    c = *p;
    p[0] = p[3];
    p[3] = c;
    c = p[1];
    p[1] = p[2];
    p[2] = c;
    arc_unused_long = *(long *)buf;
}
