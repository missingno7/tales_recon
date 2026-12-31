extern char G_h01_6F40[1];
extern int request_disk();
extern int LoadIT();

recovered()
{
    int i;

    request_disk(2);
    for (i = 1; i < 11; ++i) {
        switch (i) {
        case 1: LoadIT(5, G_h01_6F40 + (long)i * 54); break;
        case 2: LoadIT(6, G_h01_6F40 + (long)i * 54); break;
        case 3: LoadIT(7, G_h01_6F40 + (long)i * 54); break;
        case 4: LoadIT(8, G_h01_6F40 + (long)i * 54); break;
        case 5: LoadIT(9, G_h01_6F40 + (long)i * 54); break;
        case 6: LoadIT(10, G_h01_6F40 + (long)i * 54); break;
        case 7: LoadIT(11, G_h01_6F40 + (long)i * 54); break;
        case 8: LoadIT(13, G_h01_6F40 + (long)i * 54); break;
        case 9: LoadIT(14, G_h01_6F40 + (long)i * 54); break;
        case 10: LoadIT(15, G_h01_6F40 + (long)i * 54); break;
        }
    }
}