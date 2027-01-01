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
extern int F_h00_307C();
extern int F_h00_34E0();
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
extern struct Segment G_h01_5E64[130];
extern struct FlightObject G_h01_606C[260];
extern int G_h01_5E42;
extern struct Sprite G_h01_54FE;

F_h05_3AF6()
{
    int i;
    struct FlightObject *shed;
    int shed_y;

    shed = &G_h01_606C[G_h01_5E64[G_h01_5E42].first_object];
    shed_y = shed->y;
    for (i = 0; i < 26; i++) {
        G_h01_54FE.y = shed_y - 2;
        F_h00_34E0(&G_h01_54FE);
        F_h00_307C();
        G_h01_54FE.y = shed_y + 2;
        F_h00_34E0(&G_h01_54FE);
        F_h00_307C();
    }
    G_h01_54FE.y = shed_y;
}
