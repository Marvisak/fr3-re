/* \modules5\system\asyncfc.c - asynchronous file update callbacks (platform independent part).
   Original range 0x401010-0x401177. Function names are ours; the original's are unknown. */

#define NULL ((void *)0)
#define MAX_ASYNC_UPDATES 16

typedef void (*AsyncUpdateFn)(void *data);

typedef struct {
    AsyncUpdateFn fn;
    void *data;
} AsyncUpdate;

extern void ErrorSetLocation(const char *file, int line, int flags);
extern void ErrorPrintf(const char *fmt, ...);
#define ERROR(msg) { ErrorSetLocation(__FILE__, __LINE__, 0); ErrorPrintf(msg); }

static AsyncUpdate asyncUpdates[MAX_ASYNC_UPDATES];

// FUNCTION: 0x401010
void AsyncInitUpdates(void)
{
    int i;

    for (i = 0; i < MAX_ASYNC_UPDATES; i++) {
        asyncUpdates[i].data = NULL;
        asyncUpdates[i].fn = NULL;
    }
}

// FUNCTION: 0x401030
void AsyncAddUpdate(AsyncUpdateFn fn, void *data)
{
    int i;

    for (i = 0; i < MAX_ASYNC_UPDATES; i++) {
        if (asyncUpdates[i].fn == fn) {
#line 69 "\modules5\system\asyncfc.c"
            ERROR("Unable to add an asynchronous file update function - it already exists");
        }
    }
    i = 0;
    while (asyncUpdates[i].fn != NULL) {
        i++;
        if (i >= MAX_ASYNC_UPDATES) {
#line 93
            ERROR("Unable to add asynchronous file update function");
            return;
        }
    }
    asyncUpdates[i].data = data;
    asyncUpdates[i].fn = fn;
}

// FUNCTION: 0x4010c0
/* 125/127: the original zeroes the index (eax) before the counter (edx); no source order or flag tried
   changes that. */
void AsyncRemoveUpdate(AsyncUpdateFn fn)
{
    int i;
    int removed;

    for (i = 0, removed = 0; i < MAX_ASYNC_UPDATES; i++) {
        if (asyncUpdates[i].fn == fn) {
            asyncUpdates[i].data = NULL;
            asyncUpdates[i].fn = NULL;
            removed++;
        }
    }
    if (removed < 1) {
#line 122
        ERROR("Unable to find asynchronous file update function to remove");
    } else if (removed > 1) {
#line 126
        ERROR("Removed more than one occurance of an asynchronous file update function");
    }
}

// FUNCTION: 0x401140
void AsyncCallUpdates(void)
{
    int i;

    for (i = 0; i < MAX_ASYNC_UPDATES; i++) {
        if (asyncUpdates[i].fn != NULL) {
            asyncUpdates[i].fn(asyncUpdates[i].data);
        }
    }
}
