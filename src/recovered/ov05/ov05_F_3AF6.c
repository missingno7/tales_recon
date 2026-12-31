/* Direct reconstruction candidate for ov05_F_3AF6. */
struct Lookup { int index; int pad; };
struct Record { char pad[4]; int value; char pad2[8]; };
extern int plane_course_segments;
extern struct Lookup plane_course_segment_objects[16];
extern struct Record plane_object_records[16];
extern int flight_shed_2_sprite_y;
extern char flight_shed_2_sprite;
extern int draw_masked_sprite();
extern int switch_display_buffer();

recovered()
{
    int i;
    struct Record *record;
    int value;

    record = &plane_object_records[plane_course_segment_objects[plane_course_segments].index];
    value = record->value;
    for (i = 0; i < 26; i++) {
        flight_shed_2_sprite_y = value - 2;
        draw_masked_sprite(&flight_shed_2_sprite);
        switch_display_buffer();
        flight_shed_2_sprite_y = value + 2;
        draw_masked_sprite(&flight_shed_2_sprite);
        switch_display_buffer();
    }
    flight_shed_2_sprite_y = value;
}
