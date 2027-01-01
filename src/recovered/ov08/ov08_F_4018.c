struct Entry { unsigned char kind; char active; char rest[4]; };
extern struct Entry *mountain_things;
extern char G_h01_12B5;
extern char G_h01_12BB;
recovered()
{
    int i, kind;
    i = 0;
    do {
        kind = mountain_things[i].kind;
        if (kind == 6 || kind == 4 || kind == 9)
            mountain_things[i].active = 0;
        ++i;
    } while (i < 25);
    G_h01_12B5 = 0;
    G_h01_12BB = 0;
}
