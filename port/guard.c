/* guard.c - a run stops at the first read of initial data that is not recovered.

   data_hunk.c holds zero where the original's initial value is unknown and lists those bytes
   (unrecovered_data). A missing table looks like any other table of zeros, so a wrong rule built
   on it goes unnoticed until a route happens to show it. The compiler reports every load and
   store of the game and of the emulated Amiga here (-fsanitize=thread, of which only the calls
   are used: no thread sanitizer is linked). A store makes a byte known. */
#include "run.h"

#include <stdio.h>
#include <string.h>

extern const uint16_t unrecovered_data[][2];        /* start, end; ends with 0, 0 */

#ifndef GUARD_UNRECOVERED_DATA
void guard_init(void) {}
#else
void guard_init(void)
{
    for (int i = 0; unrecovered_data[i][1]; i++)
        for (int at = unrecovered_data[i][0]; at < unrecovered_data[i][1]; at++) run->unknown[at] = 1;
}

void *__real_memset(void *to, int value, size_t size);

static void reading(uintptr_t address, uint32_t size, void *reader)
{
    uintptr_t at = run ? address - (uintptr_t)run->data : DATA_BYTES;
    if (at >= DATA_BYTES) return;
    for (uint32_t i = 0; i < size && at + i < DATA_BYTES; i++)
        if (run->unknown[at + i]) {
            char what[96];
            snprintf(what, sizeof what, "read of unrecovered initial data at %04X by the code at %p", (unsigned)(at + i), reader);
            run->unknown[at + i] = 0;                        /* once a byte */
            platform_fault(what);
        }
}

static void writing(uintptr_t address, uint32_t size)
{
    uintptr_t at = run ? address - (uintptr_t)run->data : DATA_BYTES;
    if (at >= DATA_BYTES) return;
    __real_memset(run->unknown + at, 0, size < DATA_BYTES - at ? size : DATA_BYTES - at);
}

#define CALLER __builtin_return_address(0)
#define ACCESS(n) \
    void __tsan_read##n(void *p) { reading((uintptr_t)p, n, CALLER); } \
    void __tsan_write##n(void *p) { writing((uintptr_t)p, n); } \
    void __tsan_unaligned_read##n(void *p) { reading((uintptr_t)p, n, CALLER); } \
    void __tsan_unaligned_write##n(void *p) { writing((uintptr_t)p, n); }
ACCESS(1) ACCESS(2) ACCESS(4) ACCESS(8) ACCESS(16)
void __tsan_read_range(void *p, uint32_t size) { reading((uintptr_t)p, size, CALLER); }
void __tsan_write_range(void *p, uint32_t size) { writing((uintptr_t)p, size); }
void __tsan_init(void) {}

/* The host C library works on the game's memory too (linked with --wrap). */
void *__real_memcpy(void *to, const void *from, size_t size);
void *__real_memmove(void *to, const void *from, size_t size);
void *__wrap_memcpy(void *to, const void *from, size_t size)
{
    reading((uintptr_t)from, size, CALLER); writing((uintptr_t)to, size);
    return __real_memcpy(to, from, size);
}
void *__wrap_memmove(void *to, const void *from, size_t size)
{
    reading((uintptr_t)from, size, CALLER); writing((uintptr_t)to, size);
    return __real_memmove(to, from, size);
}
void *__wrap_memset(void *to, int value, size_t size) { writing((uintptr_t)to, size); return __real_memset(to, value, size); }

size_t __real_strlen(const char *text);
int __real_strcmp(const char *a, const char *b);
char *__real_strcpy(char *to, const char *from);
char *__real_strncpy(char *to, const char *from, size_t size);
char *__real_strcat(char *to, const char *from);
char *__real_strncat(char *to, const char *from, size_t size);
static void reading_text(const char *text, void *reader) { reading((uintptr_t)text, __real_strlen(text) + 1, reader); }
size_t __wrap_strlen(const char *text) { reading_text(text, CALLER); return __real_strlen(text); }
int __wrap_strcmp(const char *a, const char *b) { reading_text(a, CALLER); reading_text(b, CALLER); return __real_strcmp(a, b); }
char *__wrap_strcpy(char *to, const char *from)
{
    reading_text(from, CALLER); writing((uintptr_t)to, __real_strlen(from) + 1);
    return __real_strcpy(to, from);
}
char *__wrap_strncpy(char *to, const char *from, size_t size)
{
    size_t length = strnlen(from, size);
    reading((uintptr_t)from, length < size ? length + 1 : size, CALLER); writing((uintptr_t)to, size);
    return __real_strncpy(to, from, size);
}
char *__wrap_strcat(char *to, const char *from)
{
    reading_text(to, CALLER); reading_text(from, CALLER);
    writing((uintptr_t)to + __real_strlen(to), __real_strlen(from) + 1);
    return __real_strcat(to, from);
}
char *__wrap_strncat(char *to, const char *from, size_t size)
{
    size_t length = strnlen(from, size);
    reading_text(to, CALLER); reading((uintptr_t)from, length < size ? length + 1 : size, CALLER);
    writing((uintptr_t)to + __real_strlen(to), length + 1);
    return __real_strncat(to, from, size);
}
#endif
