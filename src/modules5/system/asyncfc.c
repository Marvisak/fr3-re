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
