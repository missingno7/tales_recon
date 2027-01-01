/* Candidate v1 for resident_F_4F40: spin while the first longword equals the
   second, then copy the second longword over the first. */
extern long game_frame_tick;
extern long last_frame_tick;

recovered()
{
    while (last_frame_tick == game_frame_tick)
        ;
    last_frame_tick = game_frame_tick;
}
