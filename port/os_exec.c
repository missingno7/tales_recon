/* os_exec.c - exec.library for the game: memory, lists, tasks, ports and devices,
   interrupts. Signatures follow the game's own declarations (16-bit results as int16_t,
   pointers as 32-bit values); arguments arrive as 32-bit slots, as on the 68000 stack. */
#include "run.h"

#include <stdlib.h>
#include <string.h>

#define MEMF_CLEAR 0x10000

int32_t AvailMem(int32_t flags) { (void)flags; return 512 * 1024; }

/* Allocate/Deallocate on a caller-owned MemHeader: the game allocates one pool, sets up
   its own MemHeader over it and checks every freed block against the pool bounds
   (free_memory_checked), so blocks must come from the pool. Exec's algorithm: sizes in
   8-byte units, first fit from the start of a free chunk, coalescing on free. */
int32_t Allocate(struct MemHeader *mh, int32_t size)
{
    uint32_t bytes = ((uint32_t)size + 7u) & ~7u;
    struct MemChunk **link = &mh->mh_First;
    if (size <= 0 || bytes > mh->mh_Free) return 0;
    for (struct MemChunk *chunk = mh->mh_First; chunk; link = &chunk->mc_Next, chunk = chunk->mc_Next) {
        if (chunk->mc_Bytes < bytes) continue;
        if (chunk->mc_Bytes == bytes) *link = chunk->mc_Next;
        else {
            struct MemChunk *rest = (struct MemChunk *)((uint8_t *)chunk + bytes);
            rest->mc_Next = chunk->mc_Next;
            rest->mc_Bytes = chunk->mc_Bytes - bytes;
            *link = rest;
        }
        mh->mh_Free -= bytes;
        return (int32_t)(intptr_t)chunk;
    }
    return 0;
}

int16_t Deallocate(struct MemHeader *mh, int32_t block, int32_t size)
{
    uint8_t *start = (uint8_t *)(intptr_t)((uint32_t)block & ~7u);
    uint32_t bytes = (((uint32_t)block & 7u) + (uint32_t)size + 7u) & ~7u;
    struct MemChunk **link = &mh->mh_First, *previous = NULL, *chunk = mh->mh_First, *freed;
    if (!block || size <= 0) return 0;
    while (chunk && (uint8_t *)chunk < start) { previous = chunk; link = &chunk->mc_Next; chunk = chunk->mc_Next; }
    freed = (struct MemChunk *)start;
    freed->mc_Bytes = bytes;
    freed->mc_Next = chunk;
    *link = freed;
    if (chunk && start + bytes == (uint8_t *)chunk) {                 /* merge with the next */
        freed->mc_Bytes += chunk->mc_Bytes;
        freed->mc_Next = chunk->mc_Next;
    }
    if (previous && (uint8_t *)previous + previous->mc_Bytes == start) { /* merge with the previous */
        previous->mc_Bytes += freed->mc_Bytes;
        previous->mc_Next = freed->mc_Next;
    }
    mh->mh_Free += bytes;
    return 0;
}

/* AllocMem carves blocks from the run's arena with exec's algorithm (Allocate), as exec carves the
   machine's free memory. The game keeps block addresses in its state; their distances from the
   arena are the same in every run. Blocks are always cleared. */
void arena_init(void)
{
    struct MemHeader *header = &run->arena_header;
    struct MemChunk *all = (struct MemChunk *)run->arena;
    all->mc_Next = NULL;
    all->mc_Bytes = sizeof run->arena;
    header->mh_First = all;
    header->mh_Lower = run->arena;
    header->mh_Upper = run->arena + sizeof run->arena;
    header->mh_Free = sizeof run->arena;
    m68k_memory(run->arena, sizeof run->arena, 0);
}

int32_t AllocMem(int32_t size, int32_t flags)
{
    int32_t block;
    (void)flags;                                 /* chip/public/clear: one arena */
    block = Allocate(&run->arena_header, size > 0 ? size : 1);
    if (block) memset((void *)(intptr_t)block, 0, (size_t)(size > 0 ? size : 1));
    else platform_log("AllocMem(%d): arena exhausted", size);
    return block;
}

int16_t FreeMem(int32_t block, int32_t size) { return Deallocate(&run->arena_header, block, size > 0 ? size : 1); }

void *amiga_alloc(uint32_t size) { return (void *)(intptr_t)AllocMem((int32_t)size, MEMF_CLEAR); }
void amiga_free(void *block, uint32_t size) { if (block) FreeMem((int32_t)(intptr_t)block, (int32_t)size); }

int16_t NewList(struct List *list)
{
    list->lh_Head = (struct Node *)&list->lh_Tail;
    list->lh_Tail = NULL;
    list->lh_TailPred = (struct Node *)&list->lh_Head;
    return 0;
}

int16_t AddTail(struct List *list, struct Node *node)
{
    struct Node *tail = (struct Node *)&list->lh_Tail;
    node->ln_Succ = tail;
    node->ln_Pred = list->lh_TailPred;
    list->lh_TailPred->ln_Succ = node;
    list->lh_TailPred = node;
    return 0;
}

int32_t RemTail(struct List *list)
{
    struct Node *node = list->lh_TailPred;
    if (node->ln_Pred == NULL) return 0;          /* empty: TailPred points at the head */
    list->lh_TailPred = node->ln_Pred;
    node->ln_Pred->ln_Succ = (struct Node *)&list->lh_Tail;
    return (int32_t)(intptr_t)node;
}

int16_t Forbid(void) { run->forbidden = 1; return 0; }
int16_t Permit(void) { run->forbidden = 0; return 0; }

/* The game's own task: a zeroed Process the startup and the input handler refer to. */
int32_t FindTask(int32_t name) { (void)name; return (int32_t)(intptr_t)run->own_task; }

/* Message ports and IO requests exist only as memory the game can fill in. */
int32_t CreatePort(int32_t name, int32_t pri) { (void)name; (void)pri; return (int32_t)(intptr_t)amiga_alloc(64); }
int16_t DeletePort(int32_t port) { amiga_free((void *)(intptr_t)port, 64); return 0; }
int32_t CreateStdIO(int32_t port) { (void)port; return (int32_t)(intptr_t)amiga_alloc(64); }
int16_t DeleteStdIO(int32_t io) { amiga_free((void *)(intptr_t)io, 64); return 0; }

/* input.device: the game adds an input handler (IND_ADDHANDLER) with DoIO; the platform
   delivers its key events to that handler (run_apply). */
int32_t OpenDevice(int32_t name, int32_t unit, int32_t io, int32_t flags)
{
    (void)unit; (void)io; (void)flags;
    platform_log("OpenDevice %s", (const char *)(intptr_t)name);
    return 0;                                    /* 0 = success */
}
int16_t CloseDevice(int32_t io) { (void)io; return 0; }

#define IOSTD_COMMAND 28                         /* offset of io_Command in an IOStdReq */
#define IOSTD_DATA 40                            /* offset of io_Data */
#define IND_ADDHANDLER 9
#define IND_REMHANDLER 10

int16_t DoIO(int32_t io)
{
    uint8_t *req = (uint8_t *)(intptr_t)io;
    uint16_t command = *(uint16_t *)(req + IOSTD_COMMAND);
    void *data = *(void **)(req + IOSTD_DATA);
    if (command == IND_ADDHANDLER) run->input_handler = data;
    else if (command == IND_REMHANDLER) run->input_handler = NULL;
    else platform_log("DoIO command %u", command);
    return 0;
}

/* Interrupts: VBlank servers (AddIntServer 5) and the audio channel vectors
   (SetIntVector 7..10) are called by the platform's VBlank and Paula sources. */
int16_t AddIntServer(int32_t number, int32_t interrupt)
{
    void **chain = run->servers[number & 7];
    for (int i = 0; i < 4; i++) if (!chain[i]) { chain[i] = (void *)(intptr_t)interrupt; break; }
    return 0;
}
int16_t RemIntServer(int32_t number, int32_t interrupt)
{
    void **chain = run->servers[number & 7];
    for (int i = 0; i < 4; i++) if (chain[i] == (void *)(intptr_t)interrupt) chain[i] = NULL;
    return 0;
}
int32_t SetIntVector(int32_t number, int32_t interrupt)
{
    void *previous = run->vectors[number & 15];
    run->vectors[number & 15] = (void *)(intptr_t)interrupt;
    return (int32_t)(intptr_t)previous;
}

/* Libraries: each base is a zeroed Library with enough space for the fields the game
   reads; the game never calls through the vectors (all calls go through the glue). */
int32_t OpenLibrary(int32_t name, int32_t version)
{
    const char *n = (const char *)(intptr_t)name;
    (void)version;
    for (int i = 0; i < 8; i++) {
        if (!run->library_names[i]) { run->library_names[i] = n; run->libraries[i].lib_Version = 34; }
        if (!strcmp(run->library_names[i], n)) { platform_log("OpenLibrary %s", n); return (int32_t)(intptr_t)&run->libraries[i]; }
    }
    return 0;
}
int16_t CloseLibrary(int32_t library) { (void)library; return 0; }
