extern long graphics_library_base;
extern long intuition_library_base;
extern long layers_library_base;
extern long screen_layer_info;
extern long screen_layer;
extern long screen_view_port;
extern long screen_copper_list_1;
extern long screen_copper_list_2;
extern long G_h01_53E8;
extern long G_h01_53F0;
extern long G_h01_53F4;
extern char extra_chip_buffers_allocated;
extern long extra_chip_buffer_1;
extern long extra_chip_buffer_2;
extern long game_memory_header;
extern long arc_file;
extern long topaz_font_handle;

struct InitBlock { char pad[12]; long field_c; long field_10; };
struct S3 { char pad[8]; long field_8; long field_c; };
struct S2 { char pad[4]; struct S3 *field_4; };
struct S1 { char pad[36]; struct S2 *field_24; };
struct S0 { struct S1 *field_0; };
extern struct InitBlock *G_h01_53EC;
extern struct S0 *workbench_view;

extern int free_scene_sample_set();
extern int shutdown_audio_and_input();
extern int fade_palette_to_black();
extern long F_h00_89D0();
extern long allocate_memory_or_report();
extern int GetPrefs();
extern int SetPrefs();
extern int free_memory_checked();
extern int free_chip_memory_pool();
extern int F_h00_897C();
extern int BltClear();
extern int Close();
extern int CloseFont();
extern int DeleteLayer();
extern int DisposeLayer();
extern int LoadView();
extern int FreeColorMap();
extern int FreeVPort();
extern int FreeCprList();
extern int CloseWorkBench();
extern int OpenWorkBench();
extern int CloseLibrary();
extern int close_streams_and_exit();

recovered()
{
    int unused;

    free_scene_sample_set();
    shutdown_audio_and_input();
    fade_palette_to_black();
    intuition_library_base = F_h00_89D0("intuition.library", 0L);
    if (!intuition_library_base)
        recovered("InitAV:\tcannot open intuition library\n");
    G_h01_53EC = allocate_memory_or_report(&game_memory_header, 0xe8L);
    GetPrefs(G_h01_53EC, 0xe8L);
    G_h01_53EC->field_c = G_h01_53F0;
    G_h01_53EC->field_10 = G_h01_53F4;
    SetPrefs(G_h01_53EC, 0xe8L, 1L);
    free_memory_checked(&game_memory_header, G_h01_53EC, 0xe8L);
    free_chip_memory_pool(0x40f10L);
    if (extra_chip_buffers_allocated) {
        if (extra_chip_buffer_1)
            F_h00_897C(extra_chip_buffer_1, 0x3e80L);
        if (extra_chip_buffer_2)
            F_h00_897C(extra_chip_buffer_2, 0x3e80L);
    } else {
        BltClear(workbench_view->field_0->field_24->field_4->field_8, 0x3e80L, 0L);
        BltClear(workbench_view->field_0->field_24->field_4->field_c, 0x3e80L, 0L);
    }
    Close(arc_file);
    CloseFont(topaz_font_handle);
    DeleteLayer(screen_layer_info, screen_layer);
    DisposeLayer(screen_layer_info);
    LoadView(workbench_view);
    FreeColorMap(G_h01_53E8);
    FreeVPort(&screen_view_port);
    FreeCprList(screen_copper_list_1);
    FreeCprList(screen_copper_list_2);
    CloseWorkBench();
    OpenWorkBench();
    CloseLibrary(layers_library_base);
    CloseLibrary(intuition_library_base);
    CloseLibrary(graphics_library_base);
    close_streams_and_exit(0);
}
