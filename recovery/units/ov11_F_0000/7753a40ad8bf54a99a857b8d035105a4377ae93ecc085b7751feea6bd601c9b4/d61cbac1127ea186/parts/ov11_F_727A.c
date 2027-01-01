extern int G_h01_1322[64];

/* 256 parts are a full turn. */
unsigned F_h11_727A(angle)
unsigned angle;
{
    return G_h01_1322[(angle >> 2) & 63];
}
