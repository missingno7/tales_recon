extern int G_h01_94BA;
extern int G_h01_94BC;
extern int G_h01_8B1C[41][4];

/* Looks for a branch to jump to: to the left (0), to the right (1) or above (2); beside the player one row
 * higher (2) or lower (3). */
F_h11_5AB0(direction, which_row, result)
int direction;
int which_row;
int *result;
{
    int found;
    int column;
    int row;

    found = 0;
    column = G_h01_94BA;
    if (direction == 1)
        column++;
    else if (direction == 0)
        column--;
    if (column < 0)
        goto invalid_row;
    if (column <= 40)
        goto select;
invalid_row:
    goto done;

select:
    if (direction == 0 || direction == 1) {
        if (which_row == 2) {
            if ((row = G_h01_94BC - 1) >= 0)
                if (G_h01_8B1C[column][row]) {
                    *result = row;
                    found = 1;
                }
        } else if (which_row == 3) {
            if ((row = G_h01_94BC + 1) < 3)
                if (G_h01_8B1C[column][row]) {
                    *result = row;
                    found = 1;
                }
        }
    } else if (direction == 2) {
        if (G_h01_94BC > 0) {
            if (G_h01_8B1C[column][G_h01_94BC - 1]) {
                *result = G_h01_94BC - 1;
                found = 1;
            }
        }
    }
done:
    return found;
}
