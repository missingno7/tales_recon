/* Candidate for resident_F_37C8: the baseline with one extra long local declared
   before the int status local, so the status word sits at the lower frame slot.
   Callee and DATA names are mechanical. */
extern long AllocMem();
extern long chip_memory_pool_base;
extern long tracked_allocation_list_head;
extern long tracked_memory_lower_bound;
extern long tracked_memory_upper_bound;
extern long tracked_free_memory_bytes;
extern long screen_colour_map;

int recovered(arg)
long arg;
{
    long tmp;
    int result;

    chip_memory_pool_base = AllocMem(arg, 0x10002L);
    if (chip_memory_pool_base == 0) {
        result = -1;
    } else {
        tracked_allocation_list_head = chip_memory_pool_base;
        tracked_memory_lower_bound = chip_memory_pool_base;
        tracked_memory_upper_bound = (long)((char *)arg + chip_memory_pool_base + 1);
        tracked_free_memory_bytes = arg - 8;
        screen_colour_map = chip_memory_pool_base;
        *(long *)screen_colour_map = 0L;
        *((long *)screen_colour_map + 1) = tracked_free_memory_bytes;
        result = 0;
    }
    return result;
}
