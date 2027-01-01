struct DP_Sample { int duration; unsigned int length_words; char *sample_data; };
struct DP_Sequence { struct DP_Sample records[1]; int terminal_duration; };
extern struct DP_Sequence G_h01_25AC;
struct DP_Sequence * noise_sample_descriptor = &G_h01_25AC;
