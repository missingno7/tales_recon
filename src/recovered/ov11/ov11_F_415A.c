struct Row {
	short word0;
	short word2;
	short unused4[4];
	short word12;
	short word14;
	short unused16[8];
};

extern short jg_player_state;
extern short jg_player_on_event;
extern short jg_player_y;
extern short jg_ridden_event_index;
extern short G_h01_A156;
extern short G_h01_A15A;
extern short jg_event_records[1];

void recovered(index, cursor, output)
short index;
short *cursor;
short *output;
{
	struct Row *row;
	short next;

	row = (struct Row *)((char *)jg_event_records + (long)index * 32L);
	if (row->word12 >= row->word14 || jg_find_event_at_world_x(*cursor) < 0) {
		jg_player_on_event = 0;
		jg_ridden_event_index = 0;
		jg_player_state = 6;
		jg_select_player_animation(6);
    } else if (G_h01_A15A == 0) {

	*cursor += 4;
	next = row->word12 * 2 + row->word2 - 26;
	if (G_h01_A156 == 0)
		G_h01_A156 = jg_player_y;
	*output += next - G_h01_A156;
	G_h01_A156 = next;
	}
}