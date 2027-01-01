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
