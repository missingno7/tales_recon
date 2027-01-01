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
