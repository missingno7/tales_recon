struct Sample {
    unsigned int field0;
    unsigned int length;
    char *data;
};
/* This function accesses entries 48..54; the complete table extent is unknown. */
extern struct Sample *audio_sample_descriptor_table[55];
extern long dt1_sample_archive;
extern unsigned long arc_record_stored_length;
extern int arc_record_stored_length_low;
extern int arc_record_unpacked_length;
extern int startup_sample_bytes;
extern char *extra_chip_buffer_2;
extern char *extra_chip_buffer_1;
extern long arc_read_index();
extern int read_arc_record_header();
extern int build_sample_octaves();
extern long Read();

recovered()
{
    int i;
    int state;
    int offset;
    int count;
    struct Sample *sample;

    offset = 0;
    arc_read_index(dt1_sample_archive);
    for (i = 0; i < 7; i++) {
        sample = audio_sample_descriptor_table[i + 48];
        if (read_arc_record_header(i + 11, dt1_sample_archive)) ;
        sample->length = arc_record_stored_length >> 1;
        sample->data = extra_chip_buffer_2 + offset;
        offset += arc_record_stored_length_low;
        Read(dt1_sample_archive, sample->data, arc_record_stored_length);
    }
    if (read_arc_record_header(18, dt1_sample_archive)) ;
    count = Read(dt1_sample_archive, extra_chip_buffer_2 + offset, arc_record_stored_length);
    build_sample_octaves(8, extra_chip_buffer_2 + offset);
    offset += arc_record_unpacked_length;
    startup_sample_bytes = offset;
    if (read_arc_record_header(19, dt1_sample_archive)) ;
    count = Read(dt1_sample_archive, extra_chip_buffer_1 + 4864, arc_record_stored_length);
    build_sample_octaves(9, extra_chip_buffer_1 + 4864);
    return 0;
}
