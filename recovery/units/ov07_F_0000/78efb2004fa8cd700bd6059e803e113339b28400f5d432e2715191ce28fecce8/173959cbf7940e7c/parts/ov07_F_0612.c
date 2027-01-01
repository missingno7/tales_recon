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
