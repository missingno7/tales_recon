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
