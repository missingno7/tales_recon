extern long Read();
extern unsigned short lzw_code_width_masks[1];
extern unsigned short lzw_bit_position;
extern unsigned short lzw_code;
extern unsigned short lzw_low_bytes;
extern unsigned short lzw_kept_bytes;
extern unsigned short lzw_bit_offset;
extern unsigned char archive_read_buffer[1];
extern unsigned char G_h01_A9CB;
extern unsigned char G_h01_A9CC[1];
extern unsigned char G_h01_A9CD;
extern long lzw_input_file_handle;
extern unsigned short lzw_code_width;

recovered()
{
    unsigned long bits;

    lzw_code = lzw_bit_position >> 3;
    lzw_bit_offset = lzw_bit_position & 7;
    lzw_bit_position += lzw_code_width;
    if (lzw_code >= 0x3fd) {
        lzw_bit_position = lzw_bit_offset + lzw_code_width;
        lzw_kept_bytes = 0x400 - lzw_code;
        archive_read_buffer[0] = archive_read_buffer[lzw_code];
        G_h01_A9CB = archive_read_buffer[lzw_code + 1];
        G_h01_A9CC[0] = archive_read_buffer[lzw_code + 2];
        G_h01_A9CD = archive_read_buffer[lzw_code + 3];
        Read(lzw_input_file_handle, archive_read_buffer + lzw_kept_bytes, (unsigned long)lzw_code);
        lzw_code = 0;
    }
    lzw_low_bytes = archive_read_buffer[lzw_code + 1];
    lzw_low_bytes <<= 8;
    lzw_low_bytes += archive_read_buffer[lzw_code];
    lzw_code = G_h01_A9CC[lzw_code];
    bits = (((unsigned long)lzw_code << 16) + lzw_low_bytes) >> lzw_bit_offset;
    return lzw_code_width_masks[(unsigned short)(lzw_code_width - 9)] & (unsigned short)bits;
}
