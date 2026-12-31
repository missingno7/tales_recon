/* Candidate v5 for resident_F_4EC6: as v4, with the byte-list walk written as a
   for loop whose increment follows the guarded call (one-factor change from v4). */
extern char active_scene_sample_set;
extern unsigned char *scene_sample_record_lists[1];
extern long scene_sample_blocks[1];
extern int free_text_block();

recovered()
{
	int i;

	if (active_scene_sample_set > -1) {
		for (i = 0; scene_sample_record_lists[active_scene_sample_set][i] != 0xff; i++) {
			if (scene_sample_blocks[i])
				free_text_block(scene_sample_blocks[i]);
		}
		active_scene_sample_set = -1;
	}
}
