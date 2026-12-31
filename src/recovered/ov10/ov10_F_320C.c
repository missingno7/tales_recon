/* Direct reconstruction candidate for ov10_F_320C. */
union Flags {
    int value;
    struct { char reserved; char bits; } bytes;
};
extern int request_disk();
extern int draw_masked_sprite();
extern char cave_back_wall_sprite;
extern char cave_front_wall_sprite;
extern char cave_right_wall_sprite;
extern char cave_left_wall_sprite;

recovered(flags)
union Flags *flags;
{
    if ((flags->value & 15) == 15)
        return;
    request_disk(2);
    if (!(flags->bytes.bits & 8)) draw_masked_sprite(&cave_back_wall_sprite);
    if (!(flags->bytes.bits & 4)) draw_masked_sprite(&cave_front_wall_sprite);
    if (!(flags->bytes.bits & 2)) draw_masked_sprite(&cave_right_wall_sprite);
    if (!(flags->bytes.bits & 1)) draw_masked_sprite(&cave_left_wall_sprite);
}
