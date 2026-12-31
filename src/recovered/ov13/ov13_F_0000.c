struct UiState {
    int x0;
    int y0;
    char pad0[48];
    char text0;
    char pad1;
    int x1;
    int y1;
    char pad2[48];
    char flag0;
    char pad3;
    int x2;
    int y2;
    char pad4[48];
    char flag1;
    char pad5;
    int x3;
    int y3;
    char pad6[48];
    char flag2;
    char pad7[379];
    int x4;
    int y4;
    char pad8[48];
    char flag3;
};

extern int investment_chart_is_shown;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern struct UiState office_scrooge_head_sprite;
extern int request_disk();
extern int LoadIT();
extern int BltBitMap();
extern int draw_masked_sprite();

recovered(a,b,c)
int a,b,c;
{
    request_disk(1);
    if (!a && c) {
        LoadIT(3,archive_image_bitmap);
        LoadIT(4,&office_scrooge_head_sprite.x1);
        LoadIT(5,&office_scrooge_head_sprite.x4);
        LoadIT(6,&office_scrooge_head_sprite.x2);
        LoadIT(7,&office_scrooge_head_sprite.x3);
        LoadIT(8,&office_scrooge_head_sprite.x0);
    }
        office_scrooge_head_sprite.x4=33;
        office_scrooge_head_sprite.y4=48;
        office_scrooge_head_sprite.flag3=0;
        office_scrooge_head_sprite.x1=120;
        office_scrooge_head_sprite.y1=8;
        office_scrooge_head_sprite.flag0=a;
        office_scrooge_head_sprite.x2=136;
        office_scrooge_head_sprite.y2=32;
        office_scrooge_head_sprite.flag1=0;
        office_scrooge_head_sprite.x3=120;
        office_scrooge_head_sprite.y3=48;
        office_scrooge_head_sprite.flag2=0;
        office_scrooge_head_sprite.x0=216;
        office_scrooge_head_sprite.y0=32;
        office_scrooge_head_sprite.text0=b;
    BltBitMap(archive_image_bitmap,0L,0L,active_screen_bitmap,
        0L,0L,320L,200L,192L,255L,0L);
    draw_masked_sprite(&office_scrooge_head_sprite.x0);
    draw_masked_sprite(&office_scrooge_head_sprite.x1);
    if (!investment_chart_is_shown)
        draw_masked_sprite(&office_scrooge_head_sprite.x4);
    if (!a) {
        draw_masked_sprite(&office_scrooge_head_sprite.x2);
        draw_masked_sprite(&office_scrooge_head_sprite.x3);
    }
}
