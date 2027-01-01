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
