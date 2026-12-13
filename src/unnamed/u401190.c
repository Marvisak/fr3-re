/* Object 3 (0x401190-0x401296): guarded aligned allocation, plus PC stubs of functions that do real work on other
   platforms. File name unknown. */

#include <stdlib.h>
#include <string.h>

/* 0x80 bytes in front of every block: the size asked for, the pointer malloc returned, then 0xae guard bytes. */
typedef struct {
    int size;
    void *mem;
    unsigned char guard[0x78];
} AlignedHeader;

#define HEADER(p) ((AlignedHeader *)((unsigned int)(p) - sizeof(AlignedHeader)))

// FUNCTION: 0x401190
void *AlignedAlloc(int size, unsigned int align)
{
    char *mem;
    char *p;
    AlignedHeader *header;

    if (!(align > 16)) {
        align = 16;
    }
    mem = malloc(size + 0x100 + align);
    p = mem + sizeof(AlignedHeader);
    p = (char *)(((unsigned int)p + (align - 1)) & -align);
    header = HEADER(p);
    header->size = size;
    header->mem = mem;
    memset(p - sizeof(header->guard), 0xae, sizeof(header->guard));
    memset(p + size, 0xea, 0x80);
    return p;
}

// FUNCTION: 0x4011f0
void AlignedFree(void *p)
{
    free(HEADER(p)->mem);
}

// FUNCTION: 0x401200
int AlignedSize(void *p)
{
    return HEADER(p)->size;
}

// FUNCTION: 0x401210
void Stub401210(void)
{
}

// FUNCTION: 0x401220
void Stub401220(void)
{
}

// FUNCTION: 0x401230
void Stub401230(void)
{
}

// FUNCTION: 0x401240
int Stub401240(void)
{
    return 0;
}

// FUNCTION: 0x401250
int Stub401250(void)
{
    return -1;
}

// FUNCTION: 0x401260
int Stub401260(void)
{
    return -1;
}

// FUNCTION: 0x401270
int Stub401270(void)
{
    return -1;
}

// FUNCTION: 0x401280
int Stub401280(void)
{
    return -1;
}

// FUNCTION: 0x401290
int Stub401290(void)
{
    return -1;
}
