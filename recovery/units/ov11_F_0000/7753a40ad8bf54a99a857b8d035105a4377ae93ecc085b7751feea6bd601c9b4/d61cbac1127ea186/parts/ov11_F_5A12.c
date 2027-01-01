#define COLUMN_WIDTH 53
extern int G_h01_37F4[40];

/* Fills the table when asked to; otherwise the x where a branch in this column ends. */
F_h11_5A12(fill, column)
int fill, column;
{
    int i;

    if (fill) {
        for (i = 0; i < 40; i++)
            G_h01_37F4[i] = (i + 1) * COLUMN_WIDTH + 2;
    } else
        return G_h01_37F4[column];
}
