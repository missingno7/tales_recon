extern int G_h01_13A2[64];

unsigned F_h11_729C(angle)
unsigned angle;
{
    return G_h01_13A2[(angle >> 2) & 63];
}
