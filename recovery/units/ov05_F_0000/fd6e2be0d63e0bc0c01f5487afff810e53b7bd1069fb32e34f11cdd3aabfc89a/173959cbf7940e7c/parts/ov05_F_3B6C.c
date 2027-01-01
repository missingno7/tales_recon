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
extern int F_h00_0FDE();
extern long F_h00_291E();
extern unsigned int F_h00_463E();
#define RUNWAY 15
#define END_OF_RUNWAY 16
struct Segment {
    int ground;
    int first_object;
};
struct FlightObject {
    unsigned char segment;
    char unused;
    int x, y;
    char timer, unused_too;
    int width, height;
    char type, state;
};
struct Size {
    int width, height;
};
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern long G_h01_5484[17];
extern int G_h01_5E42;
extern char G_h01_5E58;
extern char G_h01_5E5F;
extern char G_h01_5E61;
extern char G_h01_5E60;
extern char G_h01_5E62;
extern struct Size *G_h01_55A0;
extern struct Size *G_h01_5898;
extern struct Sprite G_h01_5B5A;
extern struct Sprite G_h01_58D2;
extern struct Sprite G_h01_5B90;
extern struct Sprite G_h01_5C32;
extern struct Sprite G_h01_5C68;
extern struct Sprite G_h01_5C9E;
extern struct Sprite G_h01_54C8;
extern struct Sprite G_h01_54FE;
extern struct Sprite G_h01_5D40;
extern struct Sprite G_h01_5AEE;
extern struct Sprite G_h01_5534[2];
extern struct Sprite G_h01_57C0[2];
extern struct Sprite G_h01_582C;
extern struct Sprite G_h01_5862;
extern struct Sprite G_h01_55A4;
extern struct Sprite G_h01_55DA;
extern struct Sprite G_h01_5610;
extern struct Sprite G_h01_567C;
extern struct Sprite G_h01_56B2;
extern struct Sprite G_h01_56E8;
extern struct Sprite G_h01_571E;
extern struct Sprite G_h01_5754;
extern struct Sprite G_h01_578A;
extern struct Sprite G_h01_5646;
extern struct Sprite G_h01_5BFC;
extern struct Sprite G_h01_5BC6;
extern struct Sprite G_h01_5B24;
extern struct Sprite G_h01_5A4C;
extern struct Sprite G_h01_5A82;
extern struct Sprite G_h01_5AB8;
extern struct Sprite G_h01_59E0;
extern struct Sprite G_h01_5A16;
extern struct Sprite G_h01_589C;
extern struct Sprite G_h01_5908;

/* Chooses the ground in quarters of the course, then the big objects, and loads their pictures. */
F_h05_3B6C()
{
    unsigned int choice;
    int j;
    int next_segment;
    int quarter;
    unsigned int ground;
    unsigned int other_ground;

    ground = 0;
    G_h01_5E5F = 0;
    G_h01_5E61 = 0;
    G_h01_5E60 = 0;
    G_h01_5E62 = 0;
    for (j = 0; j < 130; j++) {
        G_h01_5E64[j].first_object = -1;
        G_h01_5E64[j].ground = 0;
    }
    for (j = 0; j < 260; j++) {
        G_h01_606C[j].segment = -1;
        G_h01_606C[j].type = -1;
    }
    next_segment = 0;
    quarter = G_h01_5E42 / 4;
    ground = F_h00_463E() % 100;
    if (ground < 8)
        ground = 7;
    else if (ground < 14)
        ground = 3;
    else if (ground < 18)
        ground = 1;
    else
        ground = 20;
    F_h05_42E6(quarter, ground, &next_segment);

    choice = F_h00_463E() % 100;
    if (choice < 33) {
        choice = F_h00_463E() & 1;
        if (choice == 1) {
            F_h05_42E6(quarter, 21, &next_segment);
            F_h05_42E6(quarter, ground, &next_segment);
        } else {
            F_h05_42E6(quarter, ground, &next_segment);
            F_h05_42E6(quarter, 21, &next_segment);
        }
        if (ground != 20) {
            ground = F_h00_463E() % 100;
            if (ground < 10)
                ground = 7;
            else if (ground < 20)
                ground = 3;
            else if (ground < 30)
                ground = 1;
            else
                ground = 20;
        }
        F_h05_42E6(quarter, ground, &next_segment);
    } else if (choice < 66) {
        for (j = 0; j < 2; j++)
            F_h05_42E6(quarter, 21, &next_segment);
        F_h05_42E6(quarter, ground, &next_segment);
    } else {
        for (j = 0; j < 3; j++) {
            if (ground != 20 && j == 1) {
                other_ground = F_h00_463E() % 100;
                if (other_ground < 10)
                    other_ground = 7;
                else if (ground < 20)
                    other_ground = 3;
                else if (ground < 30)
                    other_ground = 1;
                else
                    other_ground = 20;
                F_h05_42E6(quarter, other_ground, &next_segment);
            } else {
                F_h05_42E6(quarter, ground, &next_segment);
            }
        }
    }

    G_h01_5E64[0].ground = RUNWAY;
    G_h01_5E64[1].ground = END_OF_RUNWAY;
    G_h01_5E64[G_h01_5E42 - 1].ground = RUNWAY;
    G_h01_5E64[G_h01_5E42].ground = END_OF_RUNWAY;

    for (j = 0; j < 17; j++)
        G_h01_5484[j] = 0;
    F_h00_0FDE(1);
    G_h01_5484[0] = F_h00_291E(0, G_h01_5484[0]);
    G_h01_5484[1] = F_h00_291E(1, G_h01_5484[1]);
    G_h01_5484[2] = F_h00_291E(2, G_h01_5484[2]);
    G_h01_5484[3] = F_h00_291E(3, G_h01_5484[3]);
    G_h01_5484[4] = F_h00_291E(4, G_h01_5484[4]);
    G_h01_5484[5] = F_h00_291E(5, G_h01_5484[5]);
    G_h01_5484[6] = F_h00_291E(6, G_h01_5484[6]);
    G_h01_5484[7] = F_h00_291E(7, G_h01_5484[7]);
    G_h01_5484[8] = F_h00_291E(8, G_h01_5484[8]);
    G_h01_5484[9] = F_h00_291E(9, G_h01_5484[9]);
    G_h01_5484[10] = F_h00_291E(10, G_h01_5484[10]);
    G_h01_5484[11] = F_h00_291E(11, G_h01_5484[11]);
    G_h01_5484[12] = F_h00_291E(12, G_h01_5484[12]);
    G_h01_5484[13] = F_h00_291E(13, G_h01_5484[13]);
    G_h01_5484[14] = F_h00_291E(14, G_h01_5484[14]);
    G_h01_5484[15] = F_h00_291E(15, G_h01_5484[15]);
    G_h01_5484[16] = F_h00_291E(16, G_h01_5484[16]);

    F_h00_291E(17, &G_h01_55A4);
    F_h00_291E(18, &G_h01_55DA);
    F_h00_291E(19, &G_h01_5610);
    F_h00_291E(20, &G_h01_567C);
    F_h00_291E(21, &G_h01_56B2);
    F_h00_291E(22, &G_h01_56E8);
    F_h00_291E(23, &G_h01_571E);
    F_h00_291E(24, &G_h01_5754);
    F_h00_291E(25, &G_h01_578A);
    F_h00_291E(26, &G_h01_54C8);
    F_h00_291E(27, &G_h01_54FE);
    F_h00_291E(32, &G_h01_5646);
    F_h00_291E(33, G_h01_5534);
    F_h00_291E(34, &G_h01_5534[1]);

    G_h01_55A0 = 0;
    if ((choice = F_h00_463E() % 6) == 0) {
        G_h01_55A0 = F_h00_291E(35, G_h01_55A0);
        G_h01_5E61 = 1;
    } else if (choice == 1) {
        G_h01_55A0 = F_h00_291E(36, G_h01_55A0);
        G_h01_5E61 = 2;
    } else if (choice == 2) {
        G_h01_55A0 = F_h00_291E(37, G_h01_55A0);
        G_h01_5E61 = 3;
    } else if (choice == 3) {
        G_h01_55A0 = F_h00_291E(38, G_h01_55A0);
        G_h01_5E61 = 4;
    } else if (choice == 4) {
        G_h01_55A0 = F_h00_291E(39, G_h01_55A0);
        G_h01_5E61 = 5;
    } else {
        G_h01_5898 = 0;
        G_h01_5898 = F_h00_291E(28, G_h01_5898);
        G_h01_5E60 = 1;
    }

    if (G_h01_5E58 != 0) {
        F_h00_291E(59, &G_h01_5C68);
        F_h00_291E(60, &G_h01_5C9E);
    } else if (F_h00_463E() % 100 < 90) {
        if (G_h01_5E61 != 3 && G_h01_5E61 != 5 &&
            G_h01_5E60 == 0)
            F_h00_291E(40, G_h01_57C0);
        else
            F_h00_291E(41, G_h01_57C0);
        F_h00_291E(41, &G_h01_57C0[1]);
        F_h00_291E(42, &G_h01_582C);
        F_h00_291E(43, &G_h01_5862);
        G_h01_5E5F = 1;
    } else if (G_h01_5E61 != 3 && G_h01_5E61 != 5 &&
               G_h01_5E60 == 0) {
        F_h00_291E(29, &G_h01_589C);
        F_h00_291E(30, &G_h01_58D2);
        F_h00_291E(31, &G_h01_5908);
        G_h01_5E62 = 1;
    }

    F_h00_291E(44, &G_h01_59E0);
    F_h00_291E(45, &G_h01_5A16);
    F_h00_291E(46, &G_h01_5A4C);
    F_h00_291E(47, &G_h01_5A82);
    F_h00_291E(48, &G_h01_5AB8);
    F_h00_291E(49, &G_h01_5AEE);
    F_h00_291E(52, &G_h01_5B24);
    F_h00_291E(53, &G_h01_5B5A);
    F_h00_291E(54, &G_h01_5B90);
    F_h00_291E(55, &G_h01_5BC6);
    F_h00_291E(56, &G_h01_5BFC);
    F_h00_291E(57, &G_h01_5C32);
    F_h00_291E(58, &G_h01_5D40);
    F_h05_467E(G_h01_5E42);
}
