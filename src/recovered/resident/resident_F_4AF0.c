/* Mechanical access view. No storage/provider ownership is claimed. */
struct Slot { char reserved[2]; int mode; char *buf; };
extern long extra_chip_buffer_1;
extern char *waveform_buffer;
extern struct Slot *noise_sample_descriptor;
extern int build_waveform_octaves();
extern int generate_audio_noise_byte();
extern int load_startup_samples();
recovered()
{
    int i,j,k;
    unsigned int noise;
    struct Slot *slot;
    long off;
    waveform_buffer = extra_chip_buffer_1;
    i=0;
    do { waveform_buffer[i]=0x5f; i++; } while(i<256);
    i=0;
    do { waveform_buffer[i]=0x90; i++; } while(i<32);
    i=128;
    do { waveform_buffer[i]=0x90; i++; } while(i<160);
    build_waveform_octaves(0);
    k=1;
    off=k*0x600;
    i=0;
    do {
        ((char *)(waveform_buffer+(i>>1)))[off]=i<<1;
        (waveform_buffer+(i>>1)+off)[64]=(255-i)<<1;
        i++;
    } while(i<128);
    i=0;
    do {
        (waveform_buffer+(i>>1)+off)[128]=i<<1;
        (waveform_buffer+(i>>1)+off)[192]=(255-i)<<1;
        i++;
    } while(i<128);
    i=0;
    do {
        ((char *)(waveform_buffer+i))[off] = ((char *)(waveform_buffer+i))[off]<128 ? ((char *)(waveform_buffer+i))[off]+128 : ((char *)(waveform_buffer+i))[off]-128;
        i++;
    } while(i<256);
    build_waveform_octaves(k);
    i=0;
    do {
        noise=generate_audio_noise_byte();
        noise+=generate_audio_noise_byte();
        noise>>=1;
        ((char *)((long)i+(long)waveform_buffer))[0xc00]=noise;
        i++;
    } while(i<0x700);
    slot=noise_sample_descriptor;
    slot->buf=waveform_buffer+0xc00;
    slot->mode=0x380;
    load_startup_samples();
}
