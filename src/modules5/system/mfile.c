/* \modules5\system\mfile.c - files read whole into memory, then read like a stdio stream.
   Original range 0x401810-0x401adb. Function names are ours. */

#include <string.h>

typedef struct {
    unsigned int bits;
} MemPoolHandle;

/* Addresses are kept as ints: the original compares them signed. */
typedef struct {
    int data;
    int pos;
    int size;
} MFile;

/* zlib 1.1.3 as this build modified it: no zalloc/zfree/opaque (state comes from SafeAlloc on a global pool),
   fields reordered. 0x2c bytes; inflate uses +0 next_in, +4 next_out, +8 avail_in, +0x10 avail_out, +0x18 msg,
   +0x1c state. */
typedef struct {
    char *next_in;
    char *next_out;
    int avail_in;
    int field_0c;
    int avail_out;
    int fields[6];
} ZStream;

extern void ErrorSetLocation(const char *file, int line, int flags);
extern void ErrorPrintf(const char *fmt, ...);
#define ERROR1(msg, a) { ErrorSetLocation(__FILE__, __LINE__, 0); ErrorPrintf(msg, a); }

extern int FileExists(const char *name);
extern void *SafeAlloc(MemPoolHandle pool, int size, int align);
extern void SafeFree(MemPoolHandle pool, void *p);
extern int FileLoad(MemPoolHandle pool, const char *name, MFile *file, int align, int flags);
extern int FileFreeData(MemPoolHandle pool, void *data);
extern int inflateInit_(ZStream *strm, const char *version, int stream_size);
extern int inflate(ZStream *strm, int flush);
extern int inflateEnd(ZStream *strm);

// FUNCTION: 0x401810
MFile *MFileOpenAligned(MemPoolHandle pool, const char *name, int align)
{
    MFile *file;

    if (!FileExists(name)) {
        return 0;
    }
    file = SafeAlloc(pool, sizeof(MFile), 0);
    if (!FileLoad(pool, name, file, align, 1)) {
        SafeFree(pool, file);
        return 0;
    }
    return file;
}

// FUNCTION: 0x401880
MFile *MFileOpen(MemPoolHandle pool, const char *name)
{
    return MFileOpenAligned(pool, name, 0);
}

// FUNCTION: 0x401890
void MFileClose(MemPoolHandle pool, MFile *file)
{
    FileFreeData(pool, (void *)file->data);
    file->data = 0;
    file->pos = 0;
    file->size = 0;
    SafeFree(pool, file);
}

// FUNCTION: 0x4018c0
int MFileRead(void *dst, int size, int count, MFile *file)
{
    if (file->pos + size * count > file->data + file->size) {
        return 0;
    }
    memcpy(dst, (void *)file->pos, size * count);
    file->pos += size * count;
    return 1;
}

// FUNCTION: 0x401910
int MFileGetc(MFile *file)
{
    int c;

    if (file->data + file->size <= file->pos) {
        c = -1;
    } else {
        c = *(unsigned char *)file->pos;
        file->pos++;
    }
    return c;
}

// FUNCTION: 0x401940
int MFileSeek(MFile *file, int offset, unsigned int origin)
{
    switch (origin) {
    case 0:
        file->pos = file->data + offset;
        break;
    case 1:
        file->pos += offset;
        break;
    case 2:
        file->pos = file->data + file->size - offset;
        break;
    default:
#line 148 "\modules5\system\mfile.c"
        ERROR1("Invalid Seek Origin (%d)", origin);
        break;
    }
    return 0;
}

// FUNCTION: 0x4019a0
int MFileTell(MFile *file)
{
    return file->pos - file->data;
}

// FUNCTION: 0x4019b0
int MFileGets(char *buf, int size, MFile *file)
{
    int i;
    char *p;

    i = 0;
    p = (char *)file->pos;
    while ((int)p - file->data < file->size && i < size - 1 && *p != '\n' && *p != '\r') {
        buf[i++] = *p++;
    }
    if ((int)p - file->data < file->size && i < size - 1 && (*p == '\n' || *p == '\r')) {
        if (p[1] == '\n') {
            buf[i++] = p[1];
            p += 2;
        } else {
            buf[i++] = *p++;
        }
    }
    buf[i++] = '\0';
    file->pos = (int)p;
    if (i == 1) {
        return 0;
    }
    return i;
}

// FUNCTION: 0x401a70
void *MFileInflate(MemPoolHandle pool, int *src, int srcSize, int align, int unused)
{
    ZStream strm;
    void *dst;
    int size;

    size = *src;
    dst = SafeAlloc(pool, size, align);
    src++;
    srcSize -= 4;
    inflateInit_(&strm, "1.1.3", sizeof(strm));
    strm.next_out = dst;
    strm.next_in = (char *)src;
    strm.avail_out = size;
    strm.avail_in = srcSize;
    inflate(&strm, 0);
    inflate(&strm, 4);
    inflateEnd(&strm);
    return dst;
}
