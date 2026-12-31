/* os.h - internal interface between the OS emulation (os_*.c) and the run (run.c). */
#ifndef OS_H
#define OS_H

#include "amiga.h"

/* exec: interrupts and multitasking state kept by the platform */
void platform_forbid(int on);
void platform_add_server(int number, void *interrupt);      /* struct Interrupt * */
void platform_remove_server(int number, void *interrupt);
void *platform_set_vector(int number, void *interrupt);     /* returns the previous one */
void platform_input_handler(void *interrupt);               /* input.device handler, NULL = none */
void *platform_vector(int number);                          /* SetIntVector's Interrupt, or NULL */
void paula_frame(void);                                     /* paula.c: one frame of sound, its interrupts */

/* What a loop pass asked of the 68000 and the blitter (work_time.c). Words are 16 pixels of
   one plane. */
enum { WORK_BLITS, WORK_BLIT_WORDS, WORK_SPRITES, WORK_SPRITE_WORDS, WORK_MASK_WORDS, WORK_CHARACTERS,
       WORK_CLEARS, WORK_LINES, WORK_BYTES_READ, WORK_KINDS };
void platform_work(int kind, uint32_t amount);
int platform_work_frames(void);                             /* A500 frames of the drawing since the last call */

#pragma pack(push, 2)
/* exec's free memory: a header and a chain of free chunks inside the memory itself. */
struct MemChunk { struct MemChunk *mc_Next; uint32_t mc_Bytes; };
struct MemHeader {
    struct Node mh_Node;
    uint16_t mh_Attributes;
    struct MemChunk *mh_First;
    uint8_t *mh_Lower, *mh_Upper;
    uint32_t mh_Free;
};

/* The part of dos.library the game reads by itself to see which disks are in (os_dos.c). */
struct DosLibrary { struct Library dl_lib; void *dl_Root; uint8_t rest[32]; };
struct RootNode { uint32_t rn_TaskArray, rn_ConsoleSegment; uint32_t rn_Time[3]; uint32_t rn_RestartSeg, rn_Info, rn_FileHandlerSegment; };
struct DosInfo { uint32_t di_McName, di_DevInfo, di_Devices, di_Handlers, di_NetHand; };
struct DeviceList {
    uint32_t dl_Next, dl_Type;
    void *dl_Task;
    uint32_t dl_Lock;
    uint32_t dl_VolumeDate[3];
    uint32_t dl_LockList, dl_DiskType, dl_unused, dl_Name;
};

/* An exec struct Interrupt: is_Data and is_Code are what a server is called with. */
struct Interrupt {
    struct Node is_Node;
    void *is_Data;
    void (*is_Code)(void);
};
#pragma pack(pop)

struct dos_memory {                                         /* BPTRs count in longs */
    struct DosLibrary library __attribute__((aligned(4)));
    struct RootNode root __attribute__((aligned(4)));
    struct DosInfo info __attribute__((aligned(4)));
    struct DeviceList nodes[4] __attribute__((aligned(4)));
    uint8_t names[4][36] __attribute__((aligned(4)));
    uint8_t drive_task[64] __attribute__((aligned(4)));
};

#endif
