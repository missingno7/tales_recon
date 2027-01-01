extern long extra_chip_buffer_1;
extern long extra_chip_buffer_2;
extern char extra_chip_buffers_allocated;
extern char request_body_front_pen;
extern char request_body_back_pen;
extern char request_body_draw_mode;
extern int request_body_left;
extern int request_body_top;
extern long request_body_font;
extern long request_body_text;
extern long request_body_next;
extern char request_button_front_pen;
extern char request_button_back_pen;
extern char request_button_draw_mode;
extern int request_button_left;
extern int request_button_top;
extern long request_button_font;
extern char *request_button_text;
extern long request_button_next;
extern long graphics_library_base;
extern long intuition_library_base;

extern int free_memory();
extern int free_chip_memory_pool();
extern int OpenWorkBench();
extern int AutoRequest();
extern int CloseLibrary();
extern int close_streams_and_exit();

recovered(arg)
long arg;
{
    if (extra_chip_buffer_1)
        free_memory(extra_chip_buffer_1, 0x3e80L);
    if (extra_chip_buffer_2)
        free_memory(extra_chip_buffer_2, 0x3e80L);
    free_chip_memory_pool(0x40f10L);
    if (extra_chip_buffers_allocated)
        OpenWorkBench();
    request_body_front_pen = 0;
    request_body_back_pen = 1;
    request_body_draw_mode = 1;
    request_body_left = 6;
    request_body_top = 3;
    request_body_font = 0;
    request_body_text = arg;
    request_body_next = 0;
    request_button_front_pen = 0;
    request_button_back_pen = 1;
    request_button_draw_mode = 1;
    request_button_left = 6;
    request_button_top = 3;
    request_button_font = 0;
    request_button_text = "OK";
    request_button_next = 0;
    AutoRequest(0L, &request_body_front_pen, 0L, &request_button_front_pen, 0L, 0L, 0x280L, 0x28L);
    CloseLibrary(graphics_library_base);
    CloseLibrary(intuition_library_base);
    close_streams_and_exit(0);
}
