/* Independent naturally allocated link harness. */
extern int recovered();
int (*candidate_reference)() = recovered;
main() { return 0; }
struct ScreenPart {
    int platform, twig, vine, second_vine, snake, monkey, treasure;
};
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
struct Step {
    struct Sprite *sprite;
    int frame;
    int duration;
    int tilt;
    int unused;
    int x, y;
};
struct Animation {
    int x, y;
    int unused;
    int step, countdown, steps;
    int draws, redrawn_by;
    struct Step *shown;
    int kind;
};
struct Tile {
    int column, row;
    int purpose_unknown, frame;
    int is_platform, snake;
    int purpose_unknown_too;
    int neighbour, other_neighbour;
    struct Animation animation;
    int draws, redrawn_by;
    int x, y;
    int state;
    int unused;
};
struct Level {
    int length;
    char *text;
};
struct Monkey {
    int climbs;
    struct Animation animation;
    int tiles[3];
    int x, y, home_x;
    int drawn_x, previous_x, drawn_y, previous_y;
    int state;
    int coconut_flies, coconut_falls;
    int coconut_x, coconut_y;
    int coconut_drawn_x, coconut_previous_x, coconut_drawn_y, coconut_previous_y;
    int countdown;
};
struct Hippo {
    int unused;
    int y;
    int is_there, kind;
    int width, height;
    int depth, depths;
    int movement;
    int restlessness;
    int x, previous_x, drawn_y, previous_y;
    int draws, redrawn_by;
};
struct Rectangle {
    int passes;
    int x, y, width, height;
    int place;
    int unused;
};
struct Twig {
    struct Animation animation;
    int state;
    int purpose_unknown;
    int x, y;
    int column, row;
    int tiles[3];
};
struct Snake {
    int column, row;
    int tile, other_tile;
    int unused;
    struct Animation animation;
    int state;
    int x, y;
    int countdown;
};
struct Vine {
    int tile, other_tile;
    int drawn_x, previous_x, drawn_y, previous_y;
    int top_x, top_y, length;
    int x, y;
    int angle, first_angle, last_angle, turn;
    int pen;
    int unused;
};
struct Goal {
    int column, row;
    int x, y;
    int draws;
};
long G_h01_46CA;
long G_h01_46CE;
long G_h01_46D2;
char *G_h01_46D6;
long G_h01_2C26;
char G_h01_2C2C;
long G_h01_46DA;
int F_h00_0FDE() { return 0; }
int F_h00_2816() { return 0; }
int F_h00_307C() { return 0; }
int F_h00_31AA() { return 0; }
int F_h00_330E() { return 0; }
int F_h00_435E() { return 0; }
int F_h00_57D2() { return 0; }
int F_h00_4D04() { return 0; }
int F_h00_4EC6() { return 0; }
int F_h00_86A8() { return 0; }
int F_h00_8A46() { return 0; }
int F_h00_8BC8() { return 0; }
int F_h00_868C() { return 0; }
int G_h01_7A94;
int G_h01_12FE;
int G_h01_94AC;
int G_h01_8A3E;
int G_h01_8A42;
int G_h01_8A3C;
int G_h01_94AE;
int G_h01_94E6;
int G_h01_94BA;
int G_h01_94BC;
int G_h01_94B8;
struct ScreenPart G_h01_8A66[13];
int G_h01_8B1C[41][4];
int G_h01_940C[40];
char G_h01_16E6[1];
long G_h01_9FA6;
int F_h00_3BD2() { return 0; }
struct Sprite *G_h01_9F4E;
struct Sprite *G_h01_9F52;
struct Sprite *G_h01_9F56;
struct Sprite *G_h01_9F8E;
struct Sprite *G_h01_9F5E;
struct Sprite *G_h01_9F62;
struct Sprite *G_h01_9FA2;
struct Sprite *G_h01_9F6A;
struct Sprite *G_h01_9F6E;
struct Sprite *G_h01_9F82;
struct Sprite *G_h01_9F7E;
struct Sprite *G_h01_9F9E;
struct Sprite *G_h01_9F66;
struct Sprite *G_h01_9F8A;
struct Sprite *G_h01_9F76;
struct Sprite *G_h01_9F92;
struct Sprite *G_h01_9F96;
struct Sprite *G_h01_9F9A;
int G_h01_8A4A;
int G_h01_8A48;
int G_h01_8A44;
int G_h01_1300[13];
int G_h01_94BE;
int F_h00_4376() { return 0; }
int G_h01_7A90;
int G_h01_94B0;
int G_h01_94C0;
int G_h01_94B4;
int G_h01_94D6;
int G_h01_94B6;
int G_h01_94D8;
int G_h01_34E6;
struct Tile G_h01_8BEC[40];
int G_h01_945C[40];
int G_h01_94D4;
long G_h01_46E6;
struct Sprite *G_h01_94DA;
int G_h01_94DE;
int G_h01_94E0;
int G_h01_94B2;
int F_h00_34E0() { return 0; }
int G_h01_94C2;
int G_h01_94C4;
int G_h01_94C6;
int G_h01_94C8;
struct Sprite *G_h01_94CA;
struct Sprite *G_h01_94CE;
int F_h00_30F0() { return 0; }
int G_h01_1708[4];
long F_h00_291E() { return 0; }
int F_h00_3C0E() { return 0; }
int F_h00_3674() { return 0; }
long F_h00_86DC() { return 0; }
struct Level *G_h01_7A96;
char G_h01_7A9A[4000];
int G_h01_8A3A;
int G_h01_8A40;
struct Sprite *G_h01_9F5A;
struct Step G_h01_94EC[10];
struct Step G_h01_958C[10];
struct Step G_h01_962C[8];
struct Step G_h01_96AC[8];
struct Step G_h01_972C[3];
struct Step G_h01_975C[3];
struct Step G_h01_978C[7];
struct Step G_h01_97FC[7];
struct Step G_h01_986C[5];
struct Step G_h01_98BC[9];
struct Step G_h01_99DC[2];
struct Step G_h01_99FC[2];
struct Step G_h01_9ABC[3];
struct Step G_h01_9AEC[1];
struct Step G_h01_9A1C[5];
struct Step G_h01_9A6C[5];
struct Step G_h01_9AFC[5];
struct Step G_h01_9B4C[7];
struct Step G_h01_9BBC[7];
struct Step G_h01_9C2C[6];
int F_h00_704E() { return 0; }
long F_h00_75D8() { return 0; }
char G_h01_46E0;
int G_h01_9FCC;
int G_h01_9F4C;
int G_h01_9FC0;
int G_h01_9FC2;
struct Step G_h01_9F0C[4];
struct Animation G_h01_9FAA;
int G_h01_9FC4;
int G_h01_9FC6;
int G_h01_9FC8;
int G_h01_9FCA;
char *G_h01_5370;
int F_h00_8B88() { return 0; }
int F_h00_8B4C() { return 0; }
int F_h00_8AA8() { return 0; }
char G_h01_46E1;
int F_h00_09C0() { return 0; }
int F_h00_8B76() { return 0; }
struct Monkey G_h01_9FCE[6];
int G_h01_34E8;
int G_h01_131A[3];
struct Step G_h01_9D2C[2];
struct Step G_h01_9D4C[2];
struct Step G_h01_9D6C[3];
struct Step G_h01_9D9C[12];
struct Step G_h01_9E5C[5];
unsigned int F_h00_463E() { return 0; }
int G_h01_34EA;
int G_h01_7A92;
int G_h01_A14E;
int G_h01_1320;
struct Hippo G_h01_A15E[24];
int G_h01_A152;
int G_h01_A158;
int G_h01_A150;
int G_h01_A15A;
int G_h01_A154;
int G_h01_A156;
struct Step G_h01_9CBC[3];
struct Step G_h01_9CEC[4];
struct Step G_h01_9EAC[6];
struct Step G_h01_9D3C[1];
struct Rectangle G_h01_34EC[40];
int G_h01_A45E;
long G_h01_A460;
long F_h00_3B16() { return 0; }
int F_h00_3B84() { return 0; }
struct Step *G_h01_94E8;
int G_h01_94E4;
struct Step G_h01_994C[9];
struct Twig G_h01_3724[5];
int G_h01_371C;
int G_h01_371E;
int G_h01_3720;
int G_h01_3722;
struct Step G_h01_9C8C[3];
int G_h01_37F2;
int G_h01_37EC;
int G_h01_37F4[40];
int G_h01_3844[40];
int G_h01_37F0;
int G_h01_37EE;
struct Snake G_h01_A464[6];
struct Vine G_h01_A554[10];
struct Goal G_h01_A6A8[3];
int G_h01_1322[64];
int G_h01_13A2[64];
/* Runtime helper link control (harness only). */
helper_export_control(a,b,c,d)
long a,b;
unsigned long c,d;
{
    float f, g;
    int k;

    f = f + g;
    if (f < g) k = 1;
    f = f / g;
    k = f;
    f = k;
    f = f * g;
    f = -f;
    f = f - g;
    if (f) k = 2;
    return 0;
}
