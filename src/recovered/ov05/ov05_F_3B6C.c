/* Worker haiku-fn-ov05_F_3B6C: structured candidate for ov05_F_3B6C (v1). */
struct Lookup { int index; int f2; };
struct Record { char b0[4]; int value; char rest[8]; };
struct Pos { int x; int y; };

extern int plane_course_segments;
extern int G_h01_5E64[1][2];
extern struct Lookup G_h01_5E66[16];
extern struct Record G_h01_606C[16];
extern char G_h01_5E5F;
extern char G_h01_5E60;
extern char G_h01_5E61;
extern char G_h01_5E62;
extern char plane_races_rival;
extern long plane_object_bitmaps[17];
extern struct Pos *G_h01_55A0;
extern struct Pos *G_h01_5898;
extern char G_h01_54C8;
extern char G_h01_54FE;
extern char G_h01_5534;
extern char G_h01_556A;
extern char G_h01_55A4;
extern char G_h01_55DA;
extern char G_h01_5610;
extern char G_h01_5646;
extern char G_h01_567C;
extern char G_h01_56B2;
extern char G_h01_56E8;
extern char G_h01_571E;
extern char G_h01_5754;
extern char G_h01_578A;
extern char G_h01_57C0;
extern char G_h01_57F6;
extern char G_h01_582C;
extern char G_h01_5862;
extern char G_h01_589C;
extern char G_h01_58D2;
extern char G_h01_5908;
extern char G_h01_59E0;
extern char G_h01_5A16;
extern char G_h01_5A4C;
extern char G_h01_5A82;
extern char G_h01_5AB8;
extern char G_h01_5AEE;
extern char G_h01_5B24;
extern char G_h01_5B5A;
extern char G_h01_5B90;
extern char G_h01_5BC6;
extern char G_h01_5BFC;
extern char G_h01_5C32;
extern char G_h01_5C68;
extern char G_h01_5C9E;
extern char G_h01_5D40;
extern unsigned int F_h00_463E();
extern int request_disk();
extern long LoadIT();
extern int plane_generate_course_segment_types();
extern int plane_populate_course_objects();

recovered()
{
    unsigned int s2;
    int j;
    int cursor;
    int delta;
    unsigned int kind;
    unsigned int r;

    kind = 0;
    G_h01_5E5F = 0;
    G_h01_5E61 = 0;
    G_h01_5E60 = 0;
    G_h01_5E62 = 0;
    for (j = 0; j < 130; j++) {
        G_h01_5E66[j].index = -1;
        G_h01_5E64[j][0] = 0;
    }
    for (j = 0; j < 260; j++) {
        G_h01_606C[j].b0[0] = -1;
        G_h01_606C[j].rest[6] = -1;
    }
    cursor = 0;
    delta = plane_course_segments / 4;
    kind = F_h00_463E() % 100;
    if (kind < 8)
        kind = 7;
    else if (kind < 14)
        kind = 3;
    else if (kind < 18)
        kind = 1;
    else
        kind = 20;
    plane_generate_course_segment_types(delta, kind, &cursor);

    s2 = F_h00_463E() % 100;
    if (s2 < 33) {
        s2 = F_h00_463E() & 1;
        if (s2 == 1) {
            plane_generate_course_segment_types(delta, 21, &cursor);
            plane_generate_course_segment_types(delta, kind, &cursor);
        } else {
            plane_generate_course_segment_types(delta, kind, &cursor);
            plane_generate_course_segment_types(delta, 21, &cursor);
        }
        if (kind != 20) {
            kind = F_h00_463E() % 100;
            if (kind < 10)
                kind = 7;
            else if (kind < 20)
                kind = 3;
            else if (kind < 30)
                kind = 1;
            else
                kind = 20;
        }
        plane_generate_course_segment_types(delta, kind, &cursor);
    } else if (s2 < 66) {
        for (j = 0; j < 2; j++)
            plane_generate_course_segment_types(delta, 21, &cursor);
        plane_generate_course_segment_types(delta, kind, &cursor);
    } else {
        for (j = 0; j < 3; j++) {
            if (kind != 20 && j == 1) {
                r = F_h00_463E() % 100;
                if (r < 10)
                    r = 7;
                else if (kind < 20)
                    r = 3;
                else if (kind < 30)
                    r = 1;
                else
                    r = 20;
                plane_generate_course_segment_types(delta, r, &cursor);
            } else {
                plane_generate_course_segment_types(delta, kind, &cursor);
            }
        }
    }

    G_h01_5E64[0][0] = 15;
    G_h01_5E66[0].f2 = 16;
    G_h01_5E64[plane_course_segments - 1][0] = 15;
    G_h01_5E64[plane_course_segments][0] = 16;

    for (j = 0; j < 17; j++)
        plane_object_bitmaps[j] = 0;
    request_disk(1);
    plane_object_bitmaps[0] = LoadIT(0, plane_object_bitmaps[0]);
    plane_object_bitmaps[1] = LoadIT(1, plane_object_bitmaps[1]);
    plane_object_bitmaps[2] = LoadIT(2, plane_object_bitmaps[2]);
    plane_object_bitmaps[3] = LoadIT(3, plane_object_bitmaps[3]);
    plane_object_bitmaps[4] = LoadIT(4, plane_object_bitmaps[4]);
    plane_object_bitmaps[5] = LoadIT(5, plane_object_bitmaps[5]);
    plane_object_bitmaps[6] = LoadIT(6, plane_object_bitmaps[6]);
    plane_object_bitmaps[7] = LoadIT(7, plane_object_bitmaps[7]);
    plane_object_bitmaps[8] = LoadIT(8, plane_object_bitmaps[8]);
    plane_object_bitmaps[9] = LoadIT(9, plane_object_bitmaps[9]);
    plane_object_bitmaps[10] = LoadIT(10, plane_object_bitmaps[10]);
    plane_object_bitmaps[11] = LoadIT(11, plane_object_bitmaps[11]);
    plane_object_bitmaps[12] = LoadIT(12, plane_object_bitmaps[12]);
    plane_object_bitmaps[13] = LoadIT(13, plane_object_bitmaps[13]);
    plane_object_bitmaps[14] = LoadIT(14, plane_object_bitmaps[14]);
    plane_object_bitmaps[15] = LoadIT(15, plane_object_bitmaps[15]);
    plane_object_bitmaps[16] = LoadIT(16, plane_object_bitmaps[16]);

    LoadIT(0x11, &G_h01_55A4);
    LoadIT(0x12, &G_h01_55DA);
    LoadIT(0x13, &G_h01_5610);
    LoadIT(0x14, &G_h01_567C);
    LoadIT(0x15, &G_h01_56B2);
    LoadIT(0x16, &G_h01_56E8);
    LoadIT(0x17, &G_h01_571E);
    LoadIT(0x18, &G_h01_5754);
    LoadIT(0x19, &G_h01_578A);
    LoadIT(0x1a, &G_h01_54C8);
    LoadIT(0x1b, &G_h01_54FE);
    LoadIT(0x20, &G_h01_5646);
    LoadIT(0x21, &G_h01_5534);
    LoadIT(0x22, &G_h01_556A);

    G_h01_55A0 = 0;
    if ((s2 = F_h00_463E() % 6) == 0) {
        G_h01_55A0 = (struct Pos *)LoadIT(0x23, G_h01_55A0);
        G_h01_5E61 = 1;
    } else if (s2 == 1) {
        G_h01_55A0 = (struct Pos *)LoadIT(0x24, G_h01_55A0);
        G_h01_5E61 = 2;
    } else if (s2 == 2) {
        G_h01_55A0 = (struct Pos *)LoadIT(0x25, G_h01_55A0);
        G_h01_5E61 = 3;
    } else if (s2 == 3) {
        G_h01_55A0 = (struct Pos *)LoadIT(0x26, G_h01_55A0);
        G_h01_5E61 = 4;
    } else if (s2 == 4) {
        G_h01_55A0 = (struct Pos *)LoadIT(0x27, G_h01_55A0);
        G_h01_5E61 = 5;
    } else {
        G_h01_5898 = 0;
        G_h01_5898 = (struct Pos *)LoadIT(0x1c, G_h01_5898);
        G_h01_5E60 = 1;
    }

    if (plane_races_rival != 0) {
        LoadIT(0x3b, &G_h01_5C68);
        LoadIT(0x3c, &G_h01_5C9E);
    } else if (F_h00_463E() % 100 < 90) {
        if (G_h01_5E61 != 3 && G_h01_5E61 != 5 && G_h01_5E60 == 0)
            LoadIT(0x28, &G_h01_57C0);
        else
            LoadIT(0x29, &G_h01_57C0);
        LoadIT(0x29, &G_h01_57F6);
        LoadIT(0x2a, &G_h01_582C);
        LoadIT(0x2b, &G_h01_5862);
        G_h01_5E5F = 1;
    } else if (G_h01_5E61 != 3 && G_h01_5E61 != 5 && G_h01_5E60 == 0) {
        LoadIT(0x1d, &G_h01_589C);
        LoadIT(0x1e, &G_h01_58D2);
        LoadIT(0x1f, &G_h01_5908);
        G_h01_5E62 = 1;
    }

    LoadIT(0x2c, &G_h01_59E0);
    LoadIT(0x2d, &G_h01_5A16);
    LoadIT(0x2e, &G_h01_5A4C);
    LoadIT(0x2f, &G_h01_5A82);
    LoadIT(0x30, &G_h01_5AB8);
    LoadIT(0x31, &G_h01_5AEE);
    LoadIT(0x34, &G_h01_5B24);
    LoadIT(0x35, &G_h01_5B5A);
    LoadIT(0x36, &G_h01_5B90);
    LoadIT(0x37, &G_h01_5BC6);
    LoadIT(0x38, &G_h01_5BFC);
    LoadIT(0x39, &G_h01_5C32);
    LoadIT(0x3a, &G_h01_5D40);
    plane_populate_course_objects(plane_course_segments);
}
