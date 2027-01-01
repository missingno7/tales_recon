#define DIRECTION 0x3f
#define UP 1
#define DOWN 5
#define FIRE 0x80
#define NO_SOUND 0
#define BUTTON_SOUND 36
struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
#define FREE_SPRITE(sprite) \
    F_h00_3AE4(sprite.planes, sprite.bitmap_bytes_per_row, sprite.bitmap_rows)
extern long G_h01_46CE;
extern long G_h01_46D2;
extern char *G_h01_46D6;
extern char G_h01_1466[1];
extern char G_h01_1766[1];
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_0640();
extern int F_h00_3AE4();
extern int F_h00_307C();
extern int F_h00_31AA();
extern int F_h00_330E();
extern int F_h00_35DC();
extern int F_h00_134C();
extern int F_h00_435E();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_86A8();
extern int F_h00_8A46();
extern long F_h00_86DC();
extern int F_h00_868C();
#define RETURN_TO_OFFICE 15
#define MONEY_SPRITE 2
extern struct Sprite G_h01_3232[8];
extern int G_h01_0A92[8];
extern char G_h01_33E2;

/* Shows the news, then the list of companies with the way back to the office as its sixteenth line. */
recovered()
{
    unsigned char key;
    int is_done;
    int i;
    int cursor_row;
    int first_line;
    int line;
    int unused;
    long main_archive;
    int unused_too;

    unused_too = 0;
    G_h01_33E2 = 0;
    F_h00_435E();
    F_h00_57D2(NO_SOUND);
    F_h00_0FDE(1);
    F_h00_291E(20, G_h01_46CE);
    DRAW_BACKGROUND();
    for (i = 0; i < 3; i++)
        F_h00_291E(G_h01_0A92[i], G_h01_3232 + i);
    main_archive = G_h01_46DA;
    F_h00_0FDE(1);
    G_h01_46DA = F_h00_86DC("DT1:invart.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    for (i = 3; i < 8; i++)
        F_h00_291E(G_h01_0A92[i], G_h01_3232 + i);
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = main_archive;
    F_h00_2816(G_h01_46DA);
    F_h00_57D2(30);
    F_h07_1424(G_h01_3232, &G_h01_3232[MONEY_SPRITE]);
    cursor_row = 0;
    line = 10;
    first_line = 10;
    F_h07_03CC();
    F_h07_04AC(first_line, line);
    F_h00_307C();
    G_h01_46D6 = G_h01_1466;
    F_h00_31AA(G_h01_1466);
    is_done = 0;
    while (is_done == 0) {
        key = F_h00_4376();
        if (key & FIRE) {
            F_h00_57D2(BUTTON_SOUND);
            if (line == RETURN_TO_OFFICE)
                is_done = 1;
            else
                is_done = F_h07_0612(line, G_h01_3232);
            F_h07_03CC();
            F_h07_04AC(first_line, line);
            F_h00_307C();
        } else {
            key &= DIRECTION;
            switch (key) {
            case UP:
                F_h00_57D2(BUTTON_SOUND);
                line--;
                line &= 15;
                cursor_row--;
                if (cursor_row < 0) {
                    first_line--;
                    first_line &= 15;
                    cursor_row = 0;
                }
                F_h07_03CC();
                F_h07_04AC(first_line, line);
                F_h00_307C();
                F_h00_86A8(10L);
                break;
            case DOWN:
                F_h00_57D2(BUTTON_SOUND);
                line++;
                line &= 15;
                cursor_row++;
                if (cursor_row > 5) {
                    first_line++;
                    first_line &= 15;
                    cursor_row = 5;
                }
                F_h07_03CC();
                F_h07_04AC(first_line, line);
                F_h00_307C();
                F_h00_86A8(10L);
                break;
            default:
                unused_too = 0;
                break;
            }
        }
    }
    F_h00_330E();
    if (G_h01_33E2) {
        F_h00_0640(1);
        F_h00_35DC(176, 60, "I'll put that", 1, 0);
        F_h00_35DC(176, 76, "order through", 1, 0);
        F_h00_35DC(176, 92, " right away,  ", 1, 0);
        F_h00_35DC(176, 108, " Mr. McDuck!", 1, 0);
        F_h00_330E();
        F_h00_307C();
        G_h01_46D6 = G_h01_1766;
        F_h00_31AA(G_h01_1766);
        if (F_h00_134C(50))
            F_h00_57D2(BUTTON_SOUND);
    }
    for (i = 0; i < 8; i++)
        FREE_SPRITE(G_h01_3232[i]);
}

struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
extern long G_h01_46CE;
extern long G_h01_46D2;
extern int F_h00_35DC();
extern int F_h00_8A46();
#define MONEY_SPRITE 2
extern struct Sprite G_h01_3232[8];

F_h07_03CC()
{
    DRAW_BACKGROUND();
    F_h07_0E06(G_h01_3232);
    F_h07_0E7C(&G_h01_3232[MONEY_SPRITE]);
    F_h00_35DC(100, 8, "STOCK PORTFOLIO", 7, 15);
    F_h00_35DC(40, 22, "COMPANY NAME", 1, 7);
    F_h00_35DC(196, 22, "PRICE", 1, 7);
    F_h00_35DC(244, 22, "SHARES", 1, 7);
}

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

#define DIRECTION 0x3f
#define RIGHT 3
#define LEFT 7
#define FIRE 0x80
#define BUTTON_SOUND 36
struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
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
#define DRAW_BACKGROUND() \
    F_h00_8A46(G_h01_46CE, 0L, 0L, G_h01_46D2, 0L, 0L, 320L, 200L, 192L, 255L, 0L)
extern long G_h01_46E6;
extern long G_h01_46CE;
extern long G_h01_46D2;
extern long G_h01_46DA;
extern int F_h00_0FDE();
extern int F_h00_2816();
extern long F_h00_291E();
extern int F_h00_3C0E();
extern int F_h00_307C();
extern int F_h00_34E0();
extern int F_h00_35DC();
extern int F_h00_09C0();
extern int F_h00_4376();
extern int F_h00_57D2();
extern int F_h00_8A46();
extern long F_h00_86DC();
extern int F_h00_868C();
extern int F_h00_8044();
#define SHARE_LIMIT 99
#define EXIT_BOX 192
#define BUY_BOX 224
#define SELL_BOX 256
#define UNUSED_BOX 288
#define SAYS_NOTHING 0
#define NOT_ENOUGH_MONEY 1
#define SHARE_SOLD 2
#define SHARE_BOUGHT 3
#define NOTHING_TO_SELL 4
#define IS_BANKRUPT 5
#define HAS_ALL_SHARES 6
#define MONEY_SPRITE 2
#define EXIT_SPRITE 3
extern struct Company G_h01_4D62[15];
extern struct TextBlock *G_h01_6EA8;
extern long G_h01_6EAC;
extern char G_h01_33E2;

/* Buys and sells one share at a time. Returns 1 when the player leaves the investments altogether, by a button
 * that cannot be chosen; else 0. key_is_held starts with what the stack held. */
F_h07_0612(company, sprites)
int company;
struct Sprite *sprites;
{
    char unused_1[72];
    int buy_picture;
    int sell_picture;
    int boxes[4];
    int button;
    int leaves;
    int unused_2;
    int key;
    int unused_3;
    int price;
    int message;
    int must_draw;
    int key_is_held;
    int length;
    char letter[2];

    letter[1] = 0;
    while ((F_h00_4376() & 128) == 128)
        ;
    buy_picture = 4;
    sell_picture = 7;
    boxes[0] = EXIT_BOX;
    boxes[1] = BUY_BOX;
    boxes[2] = SELL_BOX;
    boxes[3] = UNUSED_BOX;
    button = 0;
    message = SAYS_NOTHING;
    leaves = 0;
    unused_2 = -1;
    unused_3 = 1;
    must_draw = 1;
    DRAW_BACKGROUND();
    G_h01_6EAC = G_h01_46DA;
    F_h00_0FDE(1);
    G_h01_46DA = F_h00_86DC("DT1:invest.arc", 1005L);
    F_h00_2816(G_h01_46DA);
    G_h01_6EA8 = 0;
    G_h01_6EA8 = F_h00_291E(company, G_h01_6EA8);

    while (leaves == 0) {
        key = (unsigned char)F_h00_4376();
        if (key & 64) {
            leaves = 1;
        } else if (key & FIRE) {
            if (key_is_held == 0) {
                F_h00_57D2(BUTTON_SOUND);
                key_is_held = 1;
                switch (button) {
                case 3:
                    leaves = 2;
                    break;
                case 0:
                    leaves = 1;
                    break;
                case 1:
                    buy_picture = 5;
                    if (price == 0) {
                        message = IS_BANKRUPT;
                    } else if (G_h01_4D62[company].shares >= SHARE_LIMIT) {
                        message = HAS_ALL_SHARES;
                    } else if (G_h01_46E6 - price >= 0) {
                        G_h01_46E6 -= price;
                        G_h01_4D62[company].shares++;
                        message = SHARE_BOUGHT;
                        G_h01_33E2 = 1;
                        key_is_held = 0;
                    } else {
                        message = NOT_ENOUGH_MONEY;
                    }
                    break;
                case 2:
                    sell_picture = 6;
                    if (G_h01_4D62[company].shares > 0) {
                        G_h01_46E6 += price;
                        G_h01_4D62[company].shares--;
                        message = SHARE_SOLD;
                        G_h01_33E2 = 1;
                        key_is_held = 0;
                    } else {
                        message = NOTHING_TO_SELL;
                    }
                    break;
                default:
                    break;
                }
                must_draw = 1;
            }
        } else {
            key &= DIRECTION;
            switch (key) {
            case LEFT:
                if (key_is_held != 0)
                    break;
                F_h00_57D2(BUTTON_SOUND);
                key_is_held = 1;
                button -= 1;
                if (button < 0)
                    button = 2;
                must_draw = 1;
                break;
            case RIGHT:
                if (key_is_held != 0)
                    break;
                key_is_held = 1;
                F_h00_57D2(BUTTON_SOUND);
                button += 1;
                if (button > 2)
                    button = 0;
                must_draw = 1;
                break;
            default:
                if (key_is_held != 0)
                    must_draw = 1;
                buy_picture = 4;
                sell_picture = 7;
                message = SAYS_NOTHING;
                key_is_held = 0;
                break;
            }
        }
        if (must_draw != 0) {
            sprites[EXIT_SPRITE].x = 192;
            sprites[EXIT_SPRITE].y = 175;
            F_h00_34E0(&sprites[EXIT_SPRITE]);
            sprites[buy_picture].x = 224;
            sprites[buy_picture].y = 175;
            F_h00_34E0(&sprites[buy_picture]);
            sprites[sell_picture].x = 256;
            sprites[sell_picture].y = 175;
            F_h00_34E0(&sprites[sell_picture]);
            F_h07_0F30(boxes[button]);
            length = F_h00_8044(&G_h01_4D62[company]);
            F_h00_35DC(160 - length * 4, 8, &G_h01_4D62[company], 7, 9);
            F_h07_0E06(sprites);
            F_h07_0E7C(&sprites[MONEY_SPRITE]);
            F_h00_35DC(35, 23, "       COMPANY DESCRIPTION      ", 1, 7);
            F_h07_18F8(company, 1, 32, 35);
            F_h00_35DC(32, 100, " TOTAL MONEY       CHART TYPE  ", 1, 7);
            letter[0] = G_h01_4D62[company].kind + 'A';
            F_h00_35DC(224, 113, letter, 1, 0);
            F_h00_35DC(96, 113, ".00", 14, 0);
            F_h00_09C0(96, 113, G_h01_46E6, 14, 0, 1);
            F_h00_35DC(32, 127, " PRICE PER SHARE  SHARES OWNED  ", 1, 7);
            F_h00_09C0(232, 140, (long)G_h01_4D62[company].shares, 14, 0, 1);
            F_h00_35DC(96, 140, ".00", 1, 0);
            price = F_h07_0EC0(company);
            F_h00_09C0(96, 140, (long)price, 1, 0, 1);
            switch (message) {
            case NOT_ENOUGH_MONEY:
                F_h00_35DC(32, 150, "    NOT ENOUGH MONEY TO BUY     ", 1, 9);
                break;
            case SAYS_NOTHING:
                F_h00_35DC(35, 150, "                                ", 0, 0);
                break;
            case SHARE_BOUGHT:
                F_h00_35DC(35, 150, "      ONE SHARE PURCHASED       ", 1, 15);
                F_h00_57D2(62);
                break;
            case SHARE_SOLD:
                F_h00_35DC(35, 150, "         ONE SHARE SOLD         ", 1, 15);
                F_h00_57D2(63);
                break;
            case NOTHING_TO_SELL:
                F_h00_35DC(35, 150, "        NO SHARES TO SELL       ", 1, 9);
                break;
            case IS_BANKRUPT:
                F_h00_35DC(35, 150, "COMPANY BANKRUPT, NO MORE SHARES", 1, 9);
                break;
            case HAS_ALL_SHARES:
                F_h00_35DC(35, 150, "       SHARE LIMIT REACHED      ", 1, 9);
                break;
            default:
                break;
            }
            F_h00_307C();
            DRAW_BACKGROUND();
            must_draw = 0;
        }
    }
    F_h00_3C0E(G_h01_6EA8);
    F_h00_868C(G_h01_46DA);
    G_h01_46DA = G_h01_6EAC;
    F_h00_0FDE(1);
    F_h00_2816(G_h01_46DA);
    return leaves - 1;
}

struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
extern char G_h01_46E1;
extern int F_h00_34E0();
extern int F_h00_09C0();

F_h07_0E06(sprite)
struct Sprite *sprite;
{
    int unused1;
    int unused2;

    sprite->x = 8;
    sprite->y = 175;
    F_h00_34E0(sprite);
    if (G_h01_46E1 < 10)
        F_h00_09C0(18, 182, (long)G_h01_46E1, 7, 1, 0);
    else
        F_h00_09C0(14, 182, (long)G_h01_46E1, 7, 1, 0);
}

struct Sprite {
    int x, y;
    int frame_bytes_per_row, frame_rows;
    int bitmap_bytes_per_row, bitmap_rows;
    char flags, depth;
    int pad;
    char *planes[8];
    char *mask;
    char frame, pad2;
};
extern long G_h01_46E6;
extern int F_h00_34E0();
extern int F_h00_09C0();

F_h07_0E7C(sprite)
struct Sprite *sprite;
{
    sprite->x = 40;
    sprite->y = 172;
    F_h00_34E0(sprite);
    F_h00_09C0(176, 175, G_h01_46E6, 1, 9, 1);
}

struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};
extern char G_h01_46E1;
extern struct Company G_h01_4D62[15];
extern unsigned char G_h01_5014[5][31];

/* The base price by the chart of the kind of company for today; it stays 1 while the chart is above 0. */
F_h07_0EC0(company)
int company;
{
    int price, base_price, percent;

    base_price = G_h01_4D62[company].base_price;
    percent = G_h01_5014[G_h01_4D62[company].kind][G_h01_46E1 - 1];
    price = base_price * percent / 100;
    if (price <= 0 && percent > 0)
        price = 1;
    return price;
}

#define DRAW_LINE(x1, y1, x2, y2) \
    F_h00_8B88(G_h01_46CA, (long)*G_h01_5370); \
    F_h00_8B4C(G_h01_46CA, (long)(x1), (long)(y1)); \
    F_h00_8AA8(G_h01_46CA, (long)(x2), (long)(y2))
extern long G_h01_46CA;
extern char *G_h01_5370;
extern int F_h00_8B88();
extern int F_h00_8B4C();
extern int F_h00_8AA8();
#define EXIT_BOX 192
#define BUY_BOX 224
#define SELL_BOX 256
#define UNUSED_BOX 288
#define DRAW_BOX(left, top, right, bottom) \
    DRAW_LINE(left, top, right, top); \
    DRAW_LINE(left, bottom, right, bottom); \
    DRAW_LINE(left, top, left, bottom); \
    DRAW_LINE(right, top, right, bottom)

F_h07_0F30(box)
int box;
{
    *G_h01_5370 = 12;
    switch (box) {
    case EXIT_BOX:
        DRAW_BOX(box, 174, box + 25, 194);
        break;
    case BUY_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case SELL_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case UNUSED_BOX:
        DRAW_BOX(box, 172, box + 24, 197);
        break;
    default:
        break;
    }
}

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

struct TextBlock {
    unsigned int length;
    char *text;
};
extern long F_h00_0976();
extern int F_h00_35DC();
extern struct TextBlock *G_h01_6EA8;

/* Part 1 is the description of the company, 2 its good and 3 its bad news. */
F_h07_18F8(unused, part, x, y)
int unused;
int part;
int x;
int y;
{
    int i;
    int lines;
    long unused_too;
    char line[60];
    long text;

    for (i = 0; i < 60; i++)
        line[i] = 0;
    text = G_h01_6EA8->text;
    text = F_h00_0976(text, line);
    text = F_h00_0976(text, line);
    if (part == 1)
        lines = 6;
    else if (part == 2) {
        for (i = 0; i < 6; i++)
            text = F_h00_0976(text, line);
        lines = 2;
    } else if (part == 3) {
        for (i = 0; i < 8; i++)
            text = F_h00_0976(text, line);
        lines = 2;
    }
    for (i = 0; i < lines; i++) {
        text = F_h00_0976(text, line);
        F_h00_35DC(x, y, line, 1, 0);
        y += 10;
    }
}

#define COMPANIES 15
#define RISEN 1
#define FALLEN 2
#define EXPECTED_RISE 3
#define EXPECTED_FALL 4
struct Company {
    char name[32];
    int base_price, shares;
    unsigned char event;
    char unused;
    int kind;
    int event_day, due_day, percent;
};
extern char G_h01_46E0;
extern char G_h01_46E1;
extern long G_h01_46E6;
extern long G_h01_46EE;
extern long G_h01_46F2;
extern long G_h01_46EA;
extern unsigned int F_h00_463E();
extern struct Company G_h01_4D62[15];
extern unsigned char G_h01_5014[5][31];
extern char G_h01_4D60;

/* Each new day: an expected event comes true, and a company without news may get one where the chart turns.
 * Whoever is poorer than the rival gets the greater gains and the smaller losses. */
F_h07_1A02()
{
    int i;
    int chance_to_rise;
    int kind;
    int direction;
    int chance_to_fall;
    int price_before;
    int price;
    int next_direction;
    int days;
    int target;
    int delay;

    for (; G_h01_4D60 < G_h01_46E1;) {
        G_h01_4D60++;
        for (i = 0; i < COMPANIES; i++) {
            if ((G_h01_4D62[i].event & 127) == EXPECTED_RISE) {
                delay = ((int)F_h00_463E() & 3) * ((G_h01_46E0 >> 1) + 1);
                if (((int)F_h00_463E() & 255) > 127)
                    delay = -delay;
                if (G_h01_4D60 >= (char)G_h01_4D62[i].due_day + delay) {
                    G_h01_4D62[i].event = RISEN;
                    G_h01_4D62[i].base_price +=
                        G_h01_4D62[i].base_price * G_h01_4D62[i].percent / 100;
                    G_h01_4D62[i].event_day = G_h01_4D60;
                }
            }
            if ((G_h01_4D62[i].event & 127) == EXPECTED_FALL) {
                if (G_h01_4D60 >= (char)G_h01_4D62[i].due_day) {
                    G_h01_4D62[i].event = FALLEN;
                    G_h01_4D62[i].base_price +=
                        G_h01_4D62[i].base_price * G_h01_4D62[i].percent / 100;
                    G_h01_4D62[i].percent *= -1;
                    G_h01_4D62[i].event_day = G_h01_4D60;
                    if (G_h01_4D62[i].base_price < 0)
                        G_h01_4D62[i].base_price = 0;
                }
            }
        }
        for (i = 0; i < COMPANIES; i++) {
            chance_to_rise = 0;
            chance_to_fall = 0;
            if (G_h01_4D62[i].event == 0) {
                kind = G_h01_4D62[i].kind;
                if (G_h01_4D60 < 30) {
                    price_before = G_h01_5014[kind][G_h01_4D60 - 1];
                    price = G_h01_5014[kind][G_h01_4D60];
                    if (price_before <= price)
                        direction = 1;
                    else
                        direction = -1;
                    days = 0;
                    next_direction = direction;
                    while (days < 15 && G_h01_4D60 + days < 31 && direction == next_direction) {
                        if (G_h01_5014[kind][G_h01_4D60 + days - 1] <=
                            G_h01_5014[kind][G_h01_4D60 + days])
                            next_direction = 1;
                        else
                            next_direction = -1;
                        days++;
                    }
                    if (direction != next_direction && next_direction == 1) {
                        chance_to_rise = 5 * (3 - G_h01_46E0) + (G_h01_4D60 >> 2);
                        if (!G_h01_4D62[i].shares)
                            chance_to_rise = chance_to_rise >> 2;
                        if (chance_to_rise > ((int)F_h00_463E() & 255)) {
                            if (G_h01_46EE + G_h01_46E6 <
                                G_h01_46F2 + G_h01_46EA)
                                target = ((int)F_h00_463E() & 15) + 110;
                            else
                                target = ((int)F_h00_463E() & 7) + 105;
                            G_h01_4D62[i].percent =
                                target - G_h01_5014[kind][G_h01_4D60 - 1];
                            G_h01_4D62[i].event = EXPECTED_RISE;
                            G_h01_4D62[i].event_day = G_h01_4D60;
                            G_h01_4D62[i].due_day =
                                (3 - G_h01_46E0) * 3 + G_h01_4D60 + (days >> 1);
                            if (G_h01_4D62[i].due_day > 30)
                                G_h01_4D62[i].due_day = 30;
                        }
                    }
                    if (direction != next_direction && next_direction == -1) {
                        chance_to_fall = 5 * (G_h01_46E0 + 1) + (G_h01_4D60 >> 2);
                        if (!G_h01_4D62[i].shares)
                            chance_to_fall = chance_to_fall >> 2;
                        if (chance_to_fall > ((int)F_h00_463E() & 255)) {
                            if (G_h01_46EE + G_h01_46E6 <
                                G_h01_46F2 + G_h01_46EA)
                                target = ((int)F_h00_463E() & 7) + 5;
                            else
                                target = ((int)F_h00_463E() & 15) + 10;
                            G_h01_4D62[i].percent =
                                -(G_h01_5014[kind][G_h01_4D60 - 1] + target);
                            G_h01_4D62[i].event = EXPECTED_FALL;
                            G_h01_4D62[i].event_day = G_h01_4D60;
                            G_h01_4D62[i].due_day =
                                (3 - G_h01_46E0) * 3 + G_h01_4D60 + (days >> 1);
                            if (G_h01_4D62[i].due_day > 30)
                                G_h01_4D62[i].due_day = 30;
                        }
                    }
                }
            }
        }
    }
}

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

extern char G_h01_33E3[11];

char *F_h07_2050(value)
long value;
{
    int i;

    G_h01_33E3[10] = 0;
    i = 10;
    do {
        G_h01_33E3[--i] = value % 10 + '0';
    } while ((value = value / 10) > 0);
    return G_h01_33E3 + i;
}

