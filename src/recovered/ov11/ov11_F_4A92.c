extern long jg_scrolling_bitmap;
extern int free_bitmap();

int recovered() {
    return free_bitmap(jg_scrolling_bitmap);
}
