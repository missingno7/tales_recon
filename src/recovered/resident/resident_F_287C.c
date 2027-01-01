extern long Seek();
extern long read_le32();
extern long read_le16();
extern long arc_offsets[104];
extern long arc_record_stored_length;
extern int arc_record_kind;
extern int arc_record_length_or_width;
extern int arc_record_height;
extern int arc_record_frames;
extern int arc_record_loop_shift;
extern int arc_record_unpacked_length;

recovered(index, fh)
int index;
long fh;
{
    long offset;
    offset = arc_offsets[index];
    Seek(fh, offset, -1L);
    read_le32(fh, &arc_record_stored_length);
    read_le16(fh, &arc_record_kind);
    read_le16(fh, &arc_record_length_or_width);
    read_le16(fh, &arc_record_height);
    read_le16(fh, &arc_record_frames);
    read_le16(fh, &arc_record_loop_shift);
    read_le16(fh, &arc_record_unpacked_length);
    return 0;
}

