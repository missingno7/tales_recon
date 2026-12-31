extern long screen_rast_port;
extern long archive_image_bitmap;
extern long active_screen_bitmap;
extern int copy_palette_to_copper_lists();
extern int draw_masked_sprite();
extern unsigned int next_random_number();
extern int BltBitMap();
extern int BltBitMapRastPort();
extern int draw_cave_actors();
extern short G_h01_060A[1];
extern short G_h01_0626[1];
extern short G_h01_0636[1];
extern short G_h01_0646[1];
extern short G_h01_0656[1];
extern char cave_cell_words[1];
extern char *screen_palette_words;
extern short cave_long_torch_sprite;
extern short cave_long_torch_sprite_y;
extern short cave_half_torch_sprite;
extern short cave_half_torch_sprite_y;
extern char cave_half_torch_sprite_frame;
extern short cave_short_torch_sprite;
extern short cave_short_torch_sprite_y;
extern char cave_short_torch_sprite_frame;
extern char cave_large_stalagmite_sprite[1];
extern char cave_small_stalagmite_sprite[1];
extern char cave_front_crack_sprite[1];
extern long cave_record_47_bitmap;
extern char cave_torch_frame;
extern char cave_previous_torch_frame;
extern char cave_elapsed_time_ticks;
extern char cave_ending;
extern char cave_long_torch_sprite_frame;
extern short cave_time_limit;
extern short cave_last_torch_ticks;
extern short cave_movement_animation_pending;

void recovered(obj, kind, frame)
short *obj;
int kind, frame;
{
    short *shape;
    int frame_index, x, y, width, height;

    if (kind == 17) {
        obj[0] = 0x52;
        obj[1] = 0x26;
        if (cave_ending == 2) {
            obj[0] = 0x53;
            obj[1] = 0x2f;
        }
        if (frame == 6) {
            obj[0] = 0x55;
            obj[1] = 0x30;
        }
        shape = G_h01_060A;
        x = obj[0] - 0x1e;
        y = obj[1] - 0x1e;
        width = 0xb4;
        height = 0xa0;
    } else if (kind == 10) {
        shape = G_h01_0626;
        x = obj[0] - 0x20;
        y = obj[1] - 0x26;
        width = 0xb4;
        height = 0x9e;
    } else if (kind == 11) {
        shape = G_h01_0636;
        x = obj[0];
        y = obj[1] - 0x26;
        width = 0xb4;
        height = 0xb4;
    } else if (kind == 13) {
        shape = G_h01_0656;
        x = obj[0];
        y = obj[1] - 0x28;
        width = 0xb4;
        height = 0xaa;
    } else {
        shape = G_h01_0646;
        x = obj[0] - 0x28;
        y = obj[1] - 0x12;
        width = 0xbe;
        height = 0x9e;
    }

    if (x < 0)
        x = 0;
    else if (x > 0x140)
        x = 0x140;
    if (y < 0)
        y = 0;
    else if (y > 0xc8)
        y = 0xc8;

    BltBitMap(archive_image_bitmap, 0L, 0L, active_screen_bitmap, 0L, 0L,
               0x140L, 0xc8L, 0xc0L, 0xffL, 0L);

    frame_index = frame;
    BltBitMapRastPort(cave_record_47_bitmap, 0L, 0L, screen_rast_port,
               (long)(shape[frame_index * 2] + obj[0] - 0x48),
               (long)(shape[frame_index * 2 + 1] + obj[1] - 0x40),
               0x90L, 0x87L, 0xeeL);

    if (cave_movement_animation_pending == 0) {
        switch (cave_torch_frame) {
        case 0:
            ((short *)(screen_palette_words + 0x36))[0] = 0x832;
            ((short *)(screen_palette_words + 0x3c))[0] = 0xb20;
            break;
        case 1:
            ((short *)(screen_palette_words + 0x36))[0] = 0x842;
            ((short *)(screen_palette_words + 0x3c))[0] = 0xb30;
            break;
        case 2:
            ((short *)(screen_palette_words + 0x36))[0] = 0x943;
            ((short *)(screen_palette_words + 0x3c))[0] = 0xa30;
            break;
        case 3:
            ((short *)(screen_palette_words + 0x36))[0] = 0x843;
            ((short *)(screen_palette_words + 0x3c))[0] = 0xa20;
            break;
        }
        copy_palette_to_copper_lists();
    }

    if ((kind == 17 && frame_index != 5 && frame_index != 6) || kind == 11)
        draw_masked_sprite(obj);

    if (cave_elapsed_time_ticks < (cave_time_limit >> 1)) {
        cave_long_torch_sprite_frame = cave_torch_frame;
        cave_long_torch_sprite = shape[frame_index * 2] + obj[0] - 0x0f;
        cave_long_torch_sprite_y = shape[frame_index * 2 + 1] + obj[1] - 0x40;
        if (cave_ending == 2) {
            cave_long_torch_sprite = shape[frame_index * 2] + 0x43;
            cave_long_torch_sprite_y = shape[frame_index * 2 + 1] - 0x1a;
        }
        draw_masked_sprite(&cave_long_torch_sprite);
    } else if (cave_elapsed_time_ticks < cave_time_limit - cave_last_torch_ticks) {
        cave_half_torch_sprite_frame = cave_torch_frame;
        cave_half_torch_sprite = shape[frame_index * 2] + obj[0] - 0x0b;
        cave_half_torch_sprite_y = shape[frame_index * 2 + 1] + obj[1] - 0x33;
        if (cave_ending == 2) {
            cave_half_torch_sprite = shape[frame_index * 2] + 0x47;
            cave_half_torch_sprite_y = shape[frame_index * 2 + 1] - 0x0d;
        }
        draw_masked_sprite(&cave_half_torch_sprite);
    } else {
        cave_short_torch_sprite_frame = cave_torch_frame;
        cave_short_torch_sprite = shape[frame_index * 2] + obj[0] - 6;
        cave_short_torch_sprite_y = shape[frame_index * 2 + 1] + obj[1] - 0x2a;
        if (cave_ending == 2) {
            cave_short_torch_sprite = shape[frame_index * 2] + 0x4c;
            cave_short_torch_sprite_y = shape[frame_index * 2 + 1] - 4;
        }
        draw_masked_sprite(&cave_short_torch_sprite);
    }

    if (kind != 11 && (kind != 17 || (kind == 17 && (frame_index == 5 || frame_index == 6))))
        draw_masked_sprite(obj);
    draw_masked_sprite(cave_front_crack_sprite);
    draw_masked_sprite(cave_small_stalagmite_sprite);
    draw_masked_sprite(cave_large_stalagmite_sprite);

    if (kind == 17 && cave_ending == 0)
        draw_cave_actors(cave_cell_words);

    cave_torch_frame = next_random_number() & 3;
    if (cave_previous_torch_frame == cave_torch_frame) {
        cave_torch_frame++;
        if (cave_torch_frame > 3)
            cave_torch_frame = 0;
    }
    cave_previous_torch_frame = cave_torch_frame;
}