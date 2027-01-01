#define FIRE 0x80
#define COMPANIES 15
#define RISEN 1
#define FALLEN 2
#define EXPECTED_RISE 3
#define EXPECTED_FALL 4
#define EVENT_IS_OVER 5
#define IS_KNOWN 0x80
struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};
struct TextBlock {
    unsigned int length;
    char *text;
};
extern char *G_h01_46D6;
extern char G_h01_1466[1];
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3C0E();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_35DC();
extern int F_h00_4376();
extern int F_h00_86A8();
extern long F_h00_86DC();
extern int F_h00_868C();
extern int F_h00_7A96();
extern struct Company G_h01_4D62[15];
extern struct TextBlock *G_h01_6EA8;
extern long G_h01_6EAC;
char *F_h07_2050();
#define SHOW_AND_WAIT_FOR_FIRE() \
    F_h00_307C(); \
    G_h01_46D6 = G_h01_1466; \
    F_h00_31AA(G_h01_1466); \
    do { \
        key = F_h00_4376(); \
        F_h00_86A8(5L); \
    } while ((key & FIRE) == 0)

/* A page for each company with news: a price that has changed, or a change the paper expects. */
F_h07_1424(calendar, money_panel)
long calendar;
long money_panel;
{
    long unused;
    int unused_too;
    int i;
    char *day;
    char *percent;
    char line[32];
    char day_line[40];
    int key;

    for (i = 0; i < COMPANIES; i++) {
        if (G_h01_4D62[i].event == 0)
            continue;
        G_h01_6EAC = G_h01_46DA;
        F_h00_0FDE(1);
        G_h01_46DA = F_h00_86DC("DT1:invest.arc", 1005L);
        F_h00_2816(G_h01_46DA);
        G_h01_6EA8 = 0;
        G_h01_6EA8 = F_h00_291E(i, G_h01_6EA8);
        switch (G_h01_4D62[i].event) {
        case RISEN:
            F_h07_1F6E(i, calendar, money_panel);
            F_h07_18F8(i, 2, 32, 35);
            line[0] = 0;
            percent = F_h07_2050((long)G_h01_4D62[i].percent);
            F_h00_7A96(line, "STOCK IS UP BY ");
            F_h00_7A96(line, percent);
            F_h00_7A96(line, "%");
            F_h00_35DC(80, 100, line, 14, 0);
            G_h01_4D62[i].event = EVENT_IS_OVER;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case FALLEN:
            F_h07_1F6E(i, calendar, money_panel);
            F_h07_18F8(i, 3, 32, 35);
            line[0] = 0;
            percent = F_h07_2050((long)G_h01_4D62[i].percent);
            F_h00_7A96(line, "STOCK IS DOWN BY ");
            F_h00_7A96(line, percent);
            F_h00_7A96(line, "%");
            F_h00_35DC(80, 100, line, 14, 0);
            G_h01_4D62[i].event = EVENT_IS_OVER;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case EXPECTED_RISE:
            F_h07_1F6E(i, calendar, money_panel);
            F_h07_18F8(i, 2, 32, 35);
            F_h00_35DC(48, 100, "MAJOR PRICE CHANGE EXPECTED", 14, 0);
            day_line[0] = 0;
            day = F_h07_2050((long)G_h01_4D62[i].due_day);
            F_h00_7A96(day_line, "ON OR AROUND DAY ");
            F_h00_7A96(day_line, day);
            F_h00_35DC(56, 110, day_line, 14, 0);
            G_h01_4D62[i].event = EXPECTED_RISE | IS_KNOWN;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case EXPECTED_FALL:
            F_h07_1F6E(i, calendar, money_panel);
            F_h07_18F8(i, 3, 32, 35);
            F_h00_35DC(48, 100, "MAJOR PRICE CHANGE EXPECTED", 14, 0);
            day_line[0] = 0;
            day = F_h07_2050((long)G_h01_4D62[i].due_day);
            F_h00_7A96(day_line, "ON OR AROUND DAY ");
            F_h00_7A96(day_line, day);
            F_h00_35DC(56, 110, day_line, 14, 0);
            G_h01_4D62[i].event = EXPECTED_FALL | IS_KNOWN;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        default:
            break;
        }
        F_h00_3C0E(G_h01_6EA8);
        F_h00_868C(G_h01_46DA);
        G_h01_46DA = G_h01_6EAC;
        F_h00_0FDE(1);
        F_h00_2816(G_h01_46DA);
    }
}
