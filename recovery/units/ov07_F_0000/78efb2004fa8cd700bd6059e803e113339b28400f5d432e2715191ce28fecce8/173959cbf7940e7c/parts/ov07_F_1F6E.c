struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_35DC();
extern int F_h00_8A46();
extern int F_h00_7A96();
extern struct Company G_h01_4D62[15];
char *F_h07_2050();

F_h07_1F6E(company, calendar, money_panel)
int company;
long calendar;
long money_panel;
{
    char line[34];
    char *day;

    DRAW_BACKGROUND();
    F_h07_0E7C(money_panel);
    F_h07_0E06(calendar);
    F_h00_35DC(96, 8, "NEWS INFORMATION", 1, 15);
    line[0] = 0;
    day = F_h07_2050((long)G_h01_4D62[(long)company].event_day);
    F_h00_7A96(line, "NEWS BULLETIN FROM DAY ");
    F_h00_7A96(line, day);
    F_h00_35DC(56, 23, line, 14, 0);
}
