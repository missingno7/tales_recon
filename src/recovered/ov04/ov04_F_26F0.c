extern long extra_chip_buffer_1;
extern long extra_chip_buffer_2;
extern char extra_chip_buffers_allocated;
extern char G_h01_53FA;
extern char G_h01_53FB;
extern char G_h01_53FC;
extern int G_h01_53FE;
extern int G_h01_5400;
extern long G_h01_5402;
extern long G_h01_5406;
extern long G_h01_540A;
extern char G_h01_540E;
extern char G_h01_540F;
extern char G_h01_5410;
extern int G_h01_5412;
extern int G_h01_5414;
extern long G_h01_5416;
extern char *G_h01_541A;
extern long G_h01_541E;
extern long graphics_library_base;
extern long intuition_library_base;

extern int F_h00_897C();
extern int free_chip_memory_pool();
extern int OpenWorkBench();
extern int AutoRequest();
extern int CloseLibrary();
extern int close_streams_and_exit();

recovered(arg)
long arg;
{
    if (extra_chip_buffer_1)
        F_h00_897C(extra_chip_buffer_1, 0x3e80L);
    if (extra_chip_buffer_2)
        F_h00_897C(extra_chip_buffer_2, 0x3e80L);
    free_chip_memory_pool(0x40f10L);
    if (extra_chip_buffers_allocated)
        OpenWorkBench();
    G_h01_53FA = 0;
    G_h01_53FB = 1;
    G_h01_53FC = 1;
    G_h01_53FE = 6;
    G_h01_5400 = 3;
    G_h01_5402 = 0;
    G_h01_5406 = arg;
    G_h01_540A = 0;
    G_h01_540E = 0;
    G_h01_540F = 1;
    G_h01_5410 = 1;
    G_h01_5412 = 6;
    G_h01_5414 = 3;
    G_h01_5416 = 0;
    G_h01_541A = "OK";
    G_h01_541E = 0;
    AutoRequest(0L, &G_h01_53FA, 0L, &G_h01_540E, 0L, 0L, 0x280L, 0x28L);
    CloseLibrary(graphics_library_base);
    CloseLibrary(intuition_library_base);
    close_streams_and_exit(0);
}
