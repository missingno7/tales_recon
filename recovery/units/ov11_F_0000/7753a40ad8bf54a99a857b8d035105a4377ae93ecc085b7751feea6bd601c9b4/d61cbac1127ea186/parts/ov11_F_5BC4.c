extern int G_h01_8B1C[41][4];

F_h11_5BC4(column, row)
int *column, *row;
{
    int i, j;

    for (i = 0; i < 6; i++)
        for (j = 0; j < 3; j++)
            if (G_h01_8B1C[i][j]) {
                *column = i;
                *row = j;
                return;
            }
}
