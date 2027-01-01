#define OF_PLAYER 10
#define COLUMN_WIDTH 53
extern int G_h01_8B1C[41][4];

/* The player is given with the size of his picture, so less counts as touched. */
F_h11_583A(x, y, width, height, who)
int x, y, width, height, who;
{
    int number, column, row, last_column, last_row;

    if (who == OF_PLAYER) {
        last_column = x + width;
        last_row = y + height;
        x = (x - 24) / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = (last_column + 24) / COLUMN_WIDTH;
        last_row = (last_row - 16) >> 5;
    } else {
        last_column = x + width;
        last_row = y + height;
        x = x / COLUMN_WIDTH;
        y = (y - 48) >> 5;
        last_column = last_column / COLUMN_WIDTH;
        last_row = (last_row - 48) >> 5;
    }
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    for (column = x; column <= last_column; column++)
        for (row = y; row <= last_row; row++) {
            number = G_h01_8B1C[column][row];
            if (number)
                F_h11_5962(number, who);
        }
}
