/* os_dos.c - dos.library for the game: Open/Read/Seek/Close on the disk images.
   A file handle is an index + 1 into an open-file table (the game only stores and passes
   it back). Seek returns the previous position, as AmigaDOS does. */
#include "run.h"

#include <string.h>

#define OFFSET_BEGINNING (-1)
#define OFFSET_CURRENT 0
#define OFFSET_END 1

/* The game's DOSBase. The game reads it directly: resident_F_2F24 walks
   DOSBase->dl_Root->rn_Info->di_DevInfo (BPTRs) to find the inserted volumes, which is how
   request_disk sees whether DT1:/DT2: are present. The port builds that tree with one
   DLT_VOLUME node per mounted disk image (dl_Task set: the volume is in a drive). */
#define BPTR(p) ((uint32_t)(uintptr_t)(p) >> 2)

void dos_init(void)
{
    struct dos_memory *dos = &run->dos;
    int count = adf_volume_count() < 4 ? adf_volume_count() : 4;
    dos->library.dl_Root = &dos->root;
    dos->root.rn_Info = BPTR(&dos->info);
    dos->info.di_DevInfo = count ? BPTR(&dos->nodes[0]) : 0;
    for (int i = 0; i < count; i++) {
        const char *name = adf_volume_name(i);
        size_t len = strlen(name) < 30 ? strlen(name) : 30;
        struct DeviceList *node = &dos->nodes[i];
        dos->names[i][0] = (uint8_t)len;
        memcpy(dos->names[i] + 1, name, len);
        node->dl_Next = i + 1 < count ? BPTR(&dos->nodes[i + 1]) : 0;
        node->dl_Type = 2;                       /* DLT_VOLUME */
        node->dl_Task = dos->drive_task;         /* mounted in a drive */
        node->dl_Name = BPTR(dos->names[i]);
    }
    CELL(struct Library *, DOSBase) = &dos->library.dl_lib;
    m68k_memory(dos, sizeof *dos, 0);            /* the game walks these through DOSBase and BPTRs */
}

int32_t Open(int32_t name, int32_t mode)
{
    const char *path = (const char *)(intptr_t)name;
    uint32_t size;
    const uint8_t *data = adf_file(path, &size);
    (void)mode;                                  /* MODE_OLDFILE only: the game writes nothing */
    if (!data) { platform_log("Open %s: not found", path); return 0; }
    for (int i = 0; i < 32; i++)
        if (!run->files[i].used) {
            run->files[i] = (struct dos_file){ data, size, 0, 1 };
            platform_log("Open %s -> %d (%u bytes)", path, i + 1, size);
            return i + 1;
        }
    return 0;
}

static struct dos_file *handle(int32_t fh) { return fh > 0 && fh <= 32 && run->files[fh - 1].used ? &run->files[fh - 1] : NULL; }

int16_t Close(int32_t fh) { struct dos_file *f = handle(fh); if (f) f->used = 0; return 0; }

int32_t Read(int32_t fh, int32_t buffer, int32_t length)
{
    struct dos_file *f = handle(fh);
    uint32_t n;
    if (!f || length < 0) return -1;
    n = f->size - f->pos < (uint32_t)length ? f->size - f->pos : (uint32_t)length;
    memcpy((void *)(intptr_t)buffer, f->data + f->pos, n);
    f->pos += n;
    platform_work(WORK_BYTES_READ, n);
    return (int32_t)n;
}

int32_t Seek(int32_t fh, int32_t position, int32_t mode)
{
    struct dos_file *f = handle(fh);
    int32_t previous, target;
    if (!f) return -1;
    previous = (int32_t)f->pos;
    target = mode == OFFSET_BEGINNING ? position : mode == OFFSET_CURRENT ? previous + position : (int32_t)f->size + position;
    if (target < 0 || (uint32_t)target > f->size) return -1;
    f->pos = (uint32_t)target;
    return previous;
}
