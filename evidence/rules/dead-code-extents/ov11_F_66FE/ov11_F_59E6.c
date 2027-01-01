#define OF_TILE 2
extern int G_h01_37EC;

recovered()
{
    int i;

    for (i = 1; i < G_h01_37EC; i++)
        F_h11_5962(i, OF_TILE);
}
