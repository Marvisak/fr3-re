/* \modules5\system\memalloc.c - named memory pools that count allocations and bytes, and a log of them.
   Original range 0x4012a0-0x40180a. The PC build has no __FILE__ reference; the name comes from the PS2 build, where
   memalloc.c follows asyncfc.c too. Function names are ours. */

#define MAX_POOLS 256
#define POOL_MAGIC 9
#define POOL_TAG 2

typedef struct {
    unsigned int magic : 4;
    unsigned int index : 12;
    unsigned int child : 1;
    unsigned int hasChildren : 1;
    unsigned int parent : 12;
    unsigned int tag : 2;
} MemPoolHandle;

typedef struct {
    MemPoolHandle handle;
    int numAllocs;
    unsigned int bytes;
    char name[60];
} MemPool;

extern void StrCopyN(char *dst, int size, const char *src);
extern void LogReset(const char *path);
extern void LogPrintf(const char *file, const char *fmt, ...);

/* Initialised, so in _DATA (0x582ab4-0x582abc); pools and memTotal are in _BSS (0x59c090, 0x5a0890). */
MemPoolHandle tempPool = { 0xf, 0xfff, 0, 0, 0xfff, 3 }; /* 0xfffcffff: no pool yet */
int numPools = 0;
int poolsEnabled = 0;
static MemPool pools[MAX_POOLS];
unsigned int memTotal;

MemPoolHandle MemCreatePool(const char *name);
void MemLogChildren(int parent);

// FUNCTION: 0x4012a0
void MemInit(void)
{
    poolsEnabled = 1;
    numPools = 0;
    tempPool = MemCreatePool("Temporary");
    LogReset("logfile\\memory.log");
}

// FUNCTION: 0x4012e0
MemPoolHandle MemCreatePool(const char *name)
{
    MemPoolHandle handle;

    pools[numPools].handle.magic = POOL_MAGIC;
    pools[numPools].handle.index = numPools;
    pools[numPools].handle.tag = POOL_TAG;
    pools[numPools].numAllocs = 0;
    pools[numPools].handle.child = 0;
    pools[numPools].bytes = 0;
    pools[numPools].handle.hasChildren = 0;
    pools[numPools].handle.parent = 0;
    StrCopyN(pools[numPools].name, sizeof(pools[numPools].name), name);
    handle = pools[numPools].handle;
    numPools++;
    return handle;
}

// FUNCTION: 0x401390
MemPoolHandle MemCreateSubPool(MemPoolHandle parent, const char *name)
{
    MemPoolHandle handle;

    pools[numPools].handle.magic = POOL_MAGIC;
    pools[numPools].handle.index = numPools;
    pools[numPools].handle.child = 1;
    pools[numPools].handle.tag = POOL_TAG;
    pools[numPools].handle.hasChildren = 0;
    pools[numPools].handle.parent = parent.index;
    pools[numPools].numAllocs = 0;
    pools[numPools].bytes = 0;
    StrCopyN(pools[numPools].name, sizeof(pools[numPools].name), name);
    handle = pools[numPools].handle;
    numPools++;
    pools[handle.parent].handle.hasChildren = 1;
    return handle;
}

// FUNCTION: 0x4014a0
MemPoolHandle MemGetTempPool(void)
{
    return tempPool;
}

// FUNCTION: 0x4014b0
int MemIsValidPool(MemPoolHandle handle)
{
    if (handle.magic != POOL_MAGIC || handle.tag != POOL_TAG || handle.index >= MAX_POOLS
            || handle.parent >= MAX_POOLS) {
        return 0;
    }
    return 1;
}

// FUNCTION: 0x401500
void MemAddAlloc(MemPoolHandle handle, int size)
{
    pools[handle.index].numAllocs++;
    pools[handle.index].bytes += size;
    while (handle.child) {
        handle = pools[handle.parent].handle;
        pools[handle.index].numAllocs++;
        pools[handle.index].bytes += size;
    }
}

// FUNCTION: 0x401590
void MemRemoveAlloc(MemPoolHandle handle, int size)
{
    pools[handle.index].numAllocs--;
    pools[handle.index].bytes -= size;
    while (handle.child) {
        handle = pools[handle.parent].handle;
        pools[handle.index].numAllocs--;
        pools[handle.index].bytes -= size;
    }
}

// FUNCTION: 0x401620
int MemGetNumAllocs(MemPoolHandle handle)
{
    return pools[handle.index].numAllocs;
}

// FUNCTION: 0x401640
unsigned int MemGetBytes(MemPoolHandle handle)
{
    return pools[handle.index].bytes;
}

// FUNCTION: 0x401660
void MemLogPools(int children)
{
    int i;

    memTotal = 0;
    LogPrintf("memory.log", "Number_of_allocations\tTotal_amount_of_memory_allocated(kb)\tName");
    for (i = 0; i < numPools; i++) {
        if (!pools[i].handle.child) {
            LogPrintf("memory.log", "%03d\t%5.1f\t\"%s\"", pools[i].numAllocs, pools[i].bytes / 1024.0f, pools[i].name);
            memTotal += pools[i].bytes;
            if (children && pools[i].handle.hasChildren) {
                MemLogChildren(i);
            }
        }
    }
    LogPrintf("memory.log", "Total memory allocated: %u", memTotal);
}

// FUNCTION: 0x401740
void MemLogChildren(int parent)
{
    int i;

    for (i = parent + 1; i < numPools; i++) {
        if (pools[i].handle.child && pools[i].handle.parent == parent) {
            LogPrintf("memory.log", "%03d\t%5.1f\t\"%s\"", pools[i].numAllocs, pools[i].bytes / 1024.0f, pools[i].name);
            memTotal += pools[i].bytes;
            if (pools[i].handle.hasChildren) {
                MemLogChildren(i);
            }
        }
    }
}
