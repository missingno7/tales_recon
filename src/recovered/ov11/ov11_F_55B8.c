struct GridRecord {
    char prefix[8];
    int code;
    int state;
    char pad12[0x1c];
    int duration;
    int counter;
    int vertical;
    int horizontal;
    char tail[4];
};

extern int G_h01_37F2;
extern int jg_camera_x;
extern int jg_full_redraw_countdown;
extern int jg_grid_tile_indices[41][4];
extern int jg_platform_records[1];
extern int jg_tile_reward_available_flags[1];
extern int *jg_foliage_sprite;
extern int *jg_diamond_sprite;
extern int jg_set_platform_record_state();
extern int draw_masked_sprite();

recovered()
{
    int row,column,base,tile,vertical,horizontal;
    struct GridRecord *object;

    if (G_h01_37F2) {
        G_h01_37F2=0;
        for (row=0;row<24;row++) {
            vertical=row*53+(!((row&1)^1)?-4:-24);
            for (column=2;column>=0;column--) {
                tile=jg_grid_tile_indices[row][column];
                if (tile) {
                    object=(struct GridRecord *)((char *)jg_platform_records+((long)tile*52));
                    if (!object->code) {
                        horizontal=column*32+48;
                        object->vertical=vertical;
                        object->horizontal=horizontal;
                    }
                }
            }
        }
    }
    base=(jg_camera_x-12)/53;
    base=(base<0)?0:base;
    for (row=6;row>=0;row--) {
        for (column=2;column>=0;column--) {
            tile=jg_grid_tile_indices[base+row][column];
            if (tile) {
                object=(struct GridRecord *)((char *)jg_platform_records+((long)tile*52));
                if (jg_full_redraw_countdown) jg_set_platform_record_state(tile,2);
                if (object->duration>0 && !object->code) {
                    jg_foliage_sprite[0]=object->vertical-jg_camera_x;
                    jg_foliage_sprite[1]=object->horizontal;
                    *((char *)jg_foliage_sprite+0x34)=object->prefix[7];
                    draw_masked_sprite(jg_foliage_sprite);
                    object->duration--;
                    if (!object->duration) object->counter=0;
                }
            }
        }
    }
    for (row=6;row>=0;row--) {
        vertical=(row+base)*53-jg_camera_x;
        for (column=2;column>=0;column--) {
            tile=jg_grid_tile_indices[base+row][column];
            if (tile) {
                object=(struct GridRecord *)((char *)jg_platform_records+((long)tile*52));
                if (object->duration>0) {
                    horizontal=column*32+48;
                    if (jg_tile_reward_available_flags[tile]>0 && !object->state) {
                        jg_diamond_sprite[0]=vertical+16;
                        jg_diamond_sprite[1]=horizontal-13;
                        draw_masked_sprite(jg_diamond_sprite);
                    }
                }
            }
        }
    }
}
