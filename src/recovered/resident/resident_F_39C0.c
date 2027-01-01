extern long tracked_free_memory_bytes;
extern int debug_printf();
recovered(label)
long label;
{
 debug_printf("%s  mem=%ld (%lx)\n",label,tracked_free_memory_bytes,tracked_free_memory_bytes);
}
