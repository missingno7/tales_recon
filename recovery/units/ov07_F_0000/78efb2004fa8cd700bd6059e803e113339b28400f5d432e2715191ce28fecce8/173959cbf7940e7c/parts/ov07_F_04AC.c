struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};
extern int F_h00_35DC();
extern int F_h00_09C0();
#define RETURN_TO_OFFICE 15
extern struct Company G_h01_4D62[15];

F_h07_04AC(first_line, selected)
int first_line;
int selected;
{
    int i;
    int line;
    int price;
    char unused[16];
    int y;
    unsigned char background;

    y = 40;
    for (i = first_line; i < first_line + 6; i++) {
        line = i & 15;
        background = 0;
        if (line == selected)
            background = 9;
        F_h00_35DC(32, y, "                                ", 1, background);
        if (line == RETURN_TO_OFFICE)
            F_h00_35DC(32, y, "RETURN TO OFFICE", 15, background);
        else {
            price = F_h07_0EC0(line);
            F_h00_09C0(248, y, (long)price, 1, background, 1);
            F_h00_35DC(32, y, G_h01_4D62[line].name, 1, background);
            F_h00_09C0(280, y, (long)G_h01_4D62[line].shares, 1, background, 1);
        }
        y += 20;
    }
}
