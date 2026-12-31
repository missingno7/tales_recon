/* ov09_F_28A0 (fleet v3; two locals without references occupy the original frame). */
extern int draw_masked_sprite();
extern int photo_foreground_1_sprite; extern int photo_foreground_2_sprite; extern int photo_foreground_3_sprite;
extern int photo_foreground_4_sprite; extern int photo_foreground_5_sprite; extern int photo_foreground_6_sprite;
extern int photo_foreground_7_sprite; extern int photo_foreground_8_sprite; extern int photo_foreground_9_sprite;
extern int photo_foreground_10_sprite; extern int photo_foreground_11_sprite; extern int photo_foreground_12_sprite;
extern int photo_foreground_13_sprite;

recovered(a) char a;
{
    long la;
    long lb;
    switch (a) {
    case 1:
        draw_masked_sprite(&photo_foreground_1_sprite);
        break;
    case 2:
        draw_masked_sprite(&photo_foreground_2_sprite);
        break;
    case 4:
        draw_masked_sprite(&photo_foreground_4_sprite);
    case 3:
        draw_masked_sprite(&photo_foreground_3_sprite);
        break;
    case 5:
        draw_masked_sprite(&photo_foreground_5_sprite);
    case 7:
        draw_masked_sprite(&photo_foreground_7_sprite);
        break;
    case 6:
        draw_masked_sprite(&photo_foreground_6_sprite);
        break;
    case 8:
        draw_masked_sprite(&photo_foreground_8_sprite);
        draw_masked_sprite(&photo_foreground_7_sprite);
        break;
    case 9:
        draw_masked_sprite(&photo_foreground_9_sprite);
    case 11:
        draw_masked_sprite(&photo_foreground_11_sprite);
        break;
    case 10:
        draw_masked_sprite(&photo_foreground_10_sprite);
        break;
    case 12:
        draw_masked_sprite(&photo_foreground_12_sprite);
        break;
    case 13:
        draw_masked_sprite(&photo_foreground_13_sprite);
        break;
    default:
        break;
    }
}
