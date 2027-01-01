#define ABS(value) ((value) < 0 ? -(value) : (value))

F_h10_2BCA(cell, other_cell)
int cell, other_cell;
{
    int rows, columns;

    rows = ABS((cell >> 3) - (other_cell >> 3));
    columns = ABS((cell & 7) - (other_cell & 7));
    return rows + columns;
}
