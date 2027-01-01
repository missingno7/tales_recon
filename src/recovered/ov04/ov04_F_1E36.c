struct RootBitMapView { unsigned short BytesPerRow; unsigned short Rows; unsigned char Flags; unsigned char Depth; unsigned short pad; unsigned char *Planes[8]; };
struct RootRasInfoView { struct RootRasInfoView *Next; struct RootBitMapView *BitMap; short RxOffset; short RyOffset; };
struct BitmapScreenRecord { char pad0[4]; long field_4; char pad8[16]; char field_18; char field_19; char field_1a; char field_1b; char field_1c; char pad1d[5]; short field_22; };
struct BitmapLayout { char pad0[8]; long planes[8]; };
struct ScreenInfo { char pad0[12]; struct BitmapScreenRecord *field_c; };
struct S53B8 { long field_0; long field_4; };

extern long G_h01_0036;
extern long G_h01_004E;
extern long G_h01_0066;
extern long G_h01_0072;
extern long G_h01_0078;
extern long G_h01_00AE;
extern long G_h01_00C0;
extern long G_h01_010E;
extern long G_h01_0126;
extern long G_h01_012C;
extern long G_h01_0132;
extern long G_h01_0138;
extern long G_h01_013E;
extern long G_h01_0144;
extern long G_h01_0174;
extern long G_h01_0180;
extern long G_h01_0186;
extern long G_h01_018C;
extern long G_h01_0192;
extern long G_h01_0198;
extern long G_h01_019E;
extern long G_h01_01AA;
extern long G_h01_01B0;
extern long G_h01_01BC;
extern long G_h01_01C2;
extern long G_h01_01C8;
extern long G_h01_01CE;
extern long G_h01_01E0;
extern long G_h01_01E6;
extern long G_h01_01F2;
extern long G_h01_01F8;
extern long G_h01_020A;

extern short bitmap_plane_count;
extern struct RootRasInfoView screen_ras_info;
extern struct RootBitMapView screen_bitmap_1;
extern struct RootBitMapView screen_bitmap_2;
extern struct BitmapScreenRecord *screen_rast_port;
extern struct BitmapLayout *archive_image_bitmap;
extern long active_screen_bitmap;
extern long topaz_font_handle;
extern long screen_foreground_pen;
extern long graphics_library_base;
extern long intuition_library_base;
extern long layers_library_base;
extern long screen_layer_info;
extern struct ScreenInfo *screen_layer;
extern long screen_bitmap_pair;
extern long screen_second_bitmap;
extern unsigned char screen_bitmap_index;
extern long screen_palette_words;
extern long topaz_font_request;
extern short topaz_font_request_height;
extern char topaz_font_request_style;
extern char topaz_font_request_flags;
extern long screen_view;
extern long screen_view_copper_list;
extern long screen_view_port;
extern long screen_view_port_colour_map;
extern short screen_view_port_width;
extern short screen_view_port_height;
extern long screen_view_port_ras_info;
extern long workbench_view;
extern long screen_copper_list_1;
extern long screen_copper_list_2;
extern long screen_colour_map;
extern long preferences;
extern long saved_key_repeat_delay;
extern long saved_key_repeat_speed;
extern char extra_chip_buffers_allocated;
extern long extra_chip_buffer_1;
extern long extra_chip_buffer_2;
extern long game_memory_header;
extern long lzw_dictionary_storage;

struct GraphicsBaseView { char pad[34]; long view; };
struct S3 { char pad[8]; long field_8; long field_c; };
struct S2 { char pad[4]; struct S3 *field_4; };
struct S1 { char pad[36]; struct S2 *field_24; };
struct S0 { struct S1 *field_0; };
struct InitBlock { char first; char pad[11]; long field_c; long field_10; };
struct Layer { char pad[0xb8]; long field_b8; };

extern long open_library();
extern int shutdown_av();
extern long AvailMem();
extern int show_system_request();
extern int initialize_chip_memory_pool();
extern int CloseWorkBench();
extern long AllocMem();
extern long NewLayer();
extern long CreateUpfrontLayer();
extern long FindTask();
extern long allocate_memory_or_report();
extern int GetPrefs();
extern int SetPrefs();
extern int free_memory_checked();
extern int InitBitMap();
extern int close_streams_and_exit();
extern int InitView();
extern int InitVPort();
extern long GetColorMap();
extern int MakeVPort();
extern int MrgCop();
extern int LoadView();
extern long OpenFont();
extern int SetFont();
extern int SetDrMd();
extern int SetAPen();
extern int SetRast();
extern int switch_display_buffer();
extern int fade_palette_to_black();
extern int FreeSprite();
extern int seed_random();
extern int initialize_audio_and_input();
extern int free_memory();
extern int CloseLibrary();

recovered()
{
    unsigned int i;
    long memory;
    struct Layer *layer;
    long size;
    long unused_slot;
    long probe;

    graphics_library_base = open_library("graphics.library", 0L);
    if (!graphics_library_base)
        shutdown_av("InitAV:\tcannot open graphics library\n");
    workbench_view = ((struct GraphicsBaseView *)graphics_library_base)->view;
    intuition_library_base = open_library("intuition.library", 0L);
    if (!intuition_library_base)
        shutdown_av("InitAV:\tcannot open intuition library\n");

    size = AvailMem(2L);
    if (size < 0x45948L)
        show_system_request("Insufficient Chip Memory!");
    i = initialize_chip_memory_pool(0x40f10L);
    if (i < 0)
        show_system_request("Memory Fragmentation:  Can't allocate enough contiguous chip memory.");

    i = CloseWorkBench();
    if (i)
        extra_chip_buffers_allocated = 1;
    else
        extra_chip_buffers_allocated = 0;
    if (extra_chip_buffers_allocated) {
        extra_chip_buffer_1 = AllocMem(0x3e80L, 0x10002L);
        extra_chip_buffer_2 = AllocMem(0x3e80L, 0x10002L);
        if (!extra_chip_buffer_1 || !extra_chip_buffer_2)
            show_system_request("Insufficient Chip Memory!");
    } else {
        extra_chip_buffer_1 = ((struct S0 *)workbench_view)->field_0->field_24->field_4->field_8;
        extra_chip_buffer_2 = ((struct S0 *)workbench_view)->field_0->field_24->field_4->field_c;
    }

    size = AvailMem(2L);
    if (size < 0x4a38L) {
        show_system_request("Insufficient Chip Memory!");
    } else {
        size = 0x4a38L;
        do {
            probe = AllocMem(size, 2L);
            if (!probe)
                size -= 0x1f4L;
        } while (!probe);
        free_memory(probe, size);
        if (size < 0x4a38L)
            show_system_request("Memory Fragmentation:  Can't allocate enough contiguous chip memory.");
    }

    layers_library_base = open_library("layers.library", 0L);
    if (!layers_library_base)
        shutdown_av("InitAV:\tcannot open layers library\n");
    screen_layer_info = NewLayer();
    if (!screen_layer_info)
        shutdown_av("InitAV:\tcannot allocate Layer_Info");

    screen_layer = CreateUpfrontLayer(screen_layer_info, &screen_bitmap_1, 0L, 0L, 0x13fL, 0xc7L, 1L);
    layer = (struct Layer *)FindTask(0L);
    layer->field_b8 = 0xffffffffL;
    preferences = allocate_memory_or_report(&game_memory_header, 0xe8L);
    GetPrefs(preferences, 0xe8L);
    ((struct InitBlock *)preferences)->first = 8;
    saved_key_repeat_delay = ((struct InitBlock *)preferences)->field_c;
    ((struct InitBlock *)preferences)->field_c = 0L;
    saved_key_repeat_speed = ((struct InitBlock *)preferences)->field_10;
    ((struct InitBlock *)preferences)->field_10 = 10L;
    SetPrefs(preferences, 0xe8L, 1L);
    free_memory_checked(&game_memory_header, preferences, 0xe8L);
    CloseLibrary(intuition_library_base);

    lzw_dictionary_storage = allocate_memory_or_report(&game_memory_header, 0x4000L);
    if (!lzw_dictionary_storage)
        close_streams_and_exit(-1);
    InitView(&screen_view);
    InitVPort(&screen_view_port);
    screen_view = &screen_view_port;

    InitBitMap(&screen_bitmap_1, (long)bitmap_plane_count, 0x140L, 0xc8L);
    memory = allocate_memory_or_report(&game_memory_header, (long)bitmap_plane_count * 0x1f40L);
    if (!memory)
        close_streams_and_exit(-1);
    for (i = 0; i < bitmap_plane_count; ++i)
        screen_bitmap_1.Planes[i] = (unsigned char *)memory + (long)i * 0x1f40L;

    InitBitMap(&screen_bitmap_2, (long)bitmap_plane_count, 0x140L, 0xc8L);
    memory = allocate_memory_or_report(&game_memory_header, (long)bitmap_plane_count * 0x1f40L);
    if (!memory)
        close_streams_and_exit(-1);
    for (i = 0; i < bitmap_plane_count; ++i)
        screen_bitmap_2.Planes[i] = (unsigned char *)memory + (long)i * 0x1f40L;

    archive_image_bitmap = allocate_memory_or_report(&game_memory_header, 0x28L);
    InitBitMap(archive_image_bitmap, (long)bitmap_plane_count, 0x140L, 0xc8L);
    memory = allocate_memory_or_report(&game_memory_header, (long)bitmap_plane_count * 0x1f40L);
    if (!memory)
        close_streams_and_exit(-1);
    for (i = 0; i < bitmap_plane_count; ++i)
        archive_image_bitmap->planes[i] = memory + (long)i * 0x1f40L;

    screen_ras_info.BitMap = &screen_bitmap_1;
    screen_ras_info.RxOffset = 0;
    screen_ras_info.RyOffset = 0;
    screen_ras_info.Next = 0L;
    screen_view_port_width = 0x140;
    screen_view_port_height = 0xc8;
    screen_view_port_ras_info = &screen_ras_info;
    screen_colour_map = GetColorMap(0x20L);
    screen_view_port_colour_map = screen_colour_map;
    screen_palette_words = ((struct S53B8 *)screen_view_port_colour_map)->field_4;
    MakeVPort(&screen_view, &screen_view_port);
    MrgCop(&screen_view);
    screen_copper_list_1 = screen_view_copper_list;
    screen_view_copper_list = 0L;
    screen_ras_info.BitMap = &screen_bitmap_2;
    screen_view_port_colour_map = screen_colour_map;
    MakeVPort(&screen_view, &screen_view_port);
    MrgCop(&screen_view);
    screen_copper_list_2 = screen_view_copper_list;
    LoadView(&screen_view);

    screen_rast_port = screen_layer->field_c;
    screen_rast_port->field_4 = (long)&screen_bitmap_1;
    screen_rast_port->field_18 = 0xff;
    screen_rast_port->field_19 = 0x1f;
    screen_rast_port->field_1a = 2;
    screen_rast_port->field_1b = 1;
    screen_rast_port->field_1c = 0;
    screen_rast_port->field_22 = -1;

    topaz_font_request = "topaz.font";
    topaz_font_request_height = 8;
    topaz_font_request_style = 0;
    topaz_font_request_flags = 0;
    topaz_font_handle = OpenFont(&topaz_font_request);
    if (!topaz_font_handle)
        shutdown_av("InitAV:\tcannot open font");
    SetFont(screen_rast_port, topaz_font_handle);
    SetDrMd(screen_rast_port, 0L);
    SetAPen(screen_rast_port, 0x1fL);
    screen_foreground_pen = (long)((char *)screen_rast_port + 0x19L);
    screen_bitmap_pair = &screen_bitmap_1;
    screen_second_bitmap = &screen_bitmap_2;
    screen_bitmap_index = 0;
    active_screen_bitmap = ((long *)&screen_bitmap_pair)[screen_bitmap_index];
    SetRast(screen_rast_port, 0L);
    switch_display_buffer();
    SetRast(screen_rast_port, 0L);
    fade_palette_to_black();
    for (i = 0; i < 8; ++i)
        FreeSprite((long)i);
    seed_random();
    initialize_audio_and_input();
}
