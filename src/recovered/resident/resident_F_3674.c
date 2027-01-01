extern int debug_printf();
extern long AvailMem();
extern int shutdown_av();
extern int close_streams_and_exit();

recovered(code)
int code;
{
    long r;

    debug_printf("ERROR #%d\n", code);
    switch (code) {
    case 2000:
        debug_printf("LoadIT() - BitMap AllocBM failed\n");
        break;
    case 6000:
        debug_printf("AllocPlane() -  AllocMem() failed\n");
        break;
    case 5000:
        debug_printf("LoadIT() - Unknown block type\n");
        break;
    }
    r = AvailMem(2L);
    debug_printf("Chip Mem: %ld ($%lx)\n", r, r);
    r = AvailMem(4L);
    debug_printf("Fast Mem: %ld ($%lx)\n", r, r);
    shutdown_av("System Error");
    close_streams_and_exit();
}
