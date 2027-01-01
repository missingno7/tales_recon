#define COLUMN_WIDTH 53
extern int G_h01_3844[40];

F_h11_5A62(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            G_h01_3844[i] = i * COLUMN_WIDTH - 2;
    } else
        return G_h01_3844[column];
}
