/* Direct reconstruction candidate for ov11_F_5AB0. */
extern int jg_player_column;
extern int jg_player_row;
extern int jg_grid_tile_indices[41][4];

recovered(direction, kind, result)
int direction;
int kind;
int *result;
{
    int found;
    int row;
    int column;

    found = 0;
    row = jg_player_column;
    if (direction == 1)
        row++;
    else if (direction == 0)
        row--;
    if (row < 0)
        goto invalid_row;
    if (row <= 40)
        goto select;
invalid_row:
    goto done;

select:
    if (direction == 0 || direction == 1) {
        if (kind == 2) {
            if ((column = jg_player_row - 1) >= 0)
                if (jg_grid_tile_indices[row][column]) {
                    *result = column;
                    found = 1;
                }
        } else if (kind == 3) {
            if ((column = jg_player_row + 1) < 3)
                if (jg_grid_tile_indices[row][column]) {
                    *result = column;
                    found = 1;
                }
            }
    } else if (direction == 2) {
        if (jg_player_row > 0) {
            if (jg_grid_tile_indices[row][jg_player_row - 1]) {
                *result = jg_player_row - 1;
                found = 1;
            }
        }
    }
done:
    return found;
}
