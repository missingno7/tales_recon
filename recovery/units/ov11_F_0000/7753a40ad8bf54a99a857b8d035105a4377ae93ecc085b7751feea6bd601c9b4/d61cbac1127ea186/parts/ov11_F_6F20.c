#define COLUMN_WIDTH 53
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
extern struct Vine G_h01_A554[10];

F_h11_6F20(column, row, number)
int column, row, number;
{
    struct Vine *vine;
    int vine_column, vine_row;

    vine = &G_h01_A554[number];
    vine_column = vine->x / COLUMN_WIDTH;
    vine_row = (vine->y - 48) >> 5;
    return vine_column == column && vine_row == row ? 1 : 0;
}
