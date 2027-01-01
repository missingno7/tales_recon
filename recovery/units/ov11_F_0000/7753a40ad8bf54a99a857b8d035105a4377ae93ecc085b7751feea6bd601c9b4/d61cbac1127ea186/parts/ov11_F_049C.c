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
extern int F_h00_3BD2();
extern struct Sprite *G_h01_9F4E;
extern struct Sprite *G_h01_9F52;
extern struct Sprite *G_h01_9F56;
extern struct Sprite *G_h01_9F8E;
extern struct Sprite *G_h01_9F5E;
extern struct Sprite *G_h01_9F62;
extern struct Sprite *G_h01_9FA2;
extern struct Sprite *G_h01_9F6A;
extern struct Sprite *G_h01_9F6E;
extern struct Sprite *G_h01_9F82;
extern struct Sprite *G_h01_9F7E;
extern struct Sprite *G_h01_9F9E;
extern struct Sprite *G_h01_9F66;
extern struct Sprite *G_h01_9F8A;
extern struct Sprite *G_h01_9F76;
extern struct Sprite *G_h01_9F92;
extern struct Sprite *G_h01_9F96;
extern struct Sprite *G_h01_9F9A;

F_h11_049C()
{
    F_h00_3BD2(G_h01_9F8E);
    F_h00_3BD2(G_h01_9F4E);
    F_h00_3BD2(G_h01_9F52);
    F_h00_3BD2(G_h01_9F56);
    F_h00_3BD2(G_h01_9F5E);
    F_h00_3BD2(G_h01_9F62);
    F_h00_3BD2(G_h01_9F66);
    F_h00_3BD2(G_h01_9F6A);
    F_h00_3BD2(G_h01_9F82);
    F_h00_3BD2(G_h01_9F7E);
    F_h00_3BD2(G_h01_9F6E);
    F_h00_3BD2(G_h01_9F76);
    F_h00_3BD2(G_h01_9F8A);
    F_h00_3BD2(G_h01_9F92);
    F_h00_3BD2(G_h01_9F96);
    F_h00_3BD2(G_h01_9F9A);
    F_h00_3BD2(G_h01_9F9E);
    F_h00_3BD2(G_h01_9FA2);
}
