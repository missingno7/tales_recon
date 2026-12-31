extern int disable_audio_channel_interrupts();
extern int clear_audio_driver_state();
extern int wait_for_next_frame_tick();
extern int remove_input_device_handler();
extern int RemIntServer();
extern int Close();
extern int free_scene_sample_set();
extern long dt1_sample_archive;
extern long dt2_sample_archive;
extern long vertical_blank_interrupt_record;
recovered()
{
 disable_audio_channel_interrupts();
 clear_audio_driver_state();
 wait_for_next_frame_tick();
 RemIntServer(5L,&vertical_blank_interrupt_record);
 remove_input_device_handler();
 free_scene_sample_set();
 Close(dt1_sample_archive);
 Close(dt2_sample_archive);
}
