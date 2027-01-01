extern int arc_stream_buffer_position;
extern int adpcm_index_steps[8];
extern int adpcm_steps[49];
extern char arc_next_byte();

void recovered(length, out)
long length;
char *out;
{
    register int nibble, delta, bit1, bit2, bit4;
    int sample, index, half, step, quarter, magnitude, i;
    unsigned char packed;

    sample = 0;
    index = 1;
    arc_stream_buffer_position = 1024;
    for (i = 0; i < length; ++i) {
        packed = arc_next_byte();
        nibble = (packed >> 4) & 15;
        magnitude = (bit4 = nibble & 4) + (bit2 = nibble & 2) + (bit1 = nibble & 1);
        step = adpcm_steps[index - 1];
        half = step >> 1;
        quarter = half >> 1;
        delta = quarter >> 1;
        index += adpcm_index_steps[magnitude];
        if (index > 0 && index <= 49) {
        } else
            index = index < 1 ? 1 : 49;
        if (bit1) delta += quarter;
        if (bit2) delta += half;
        if (bit4) delta += step;
        sample += nibble & 8 ? -delta : delta;
        *out = sample >> 4;
        out++;

        nibble = packed;
        nibble &= 15;
        magnitude = (bit4 = nibble & 4) + (bit2 = nibble & 2) + (bit1 = nibble & 1);
        step = adpcm_steps[index - 1];
        half = step >> 1;
        quarter = half >> 1;
        delta = quarter >> 1;
        index += adpcm_index_steps[magnitude];
        if (index > 0 && index <= 49) {
        } else
            index = index < 1 ? 1 : 49;
        if (bit1) delta += quarter;
        if (bit2) delta += half;
        if (bit4) delta += step;
        sample += nibble & 8 ? -delta : delta;
        *out = sample >> 4;
        out++;
    }
}
