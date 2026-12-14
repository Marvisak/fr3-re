/* Object 424: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern int get_game_memory_pool(int pool);
extern void *safe_malloc_aligned_memory(int pool, int size, int align);
extern void safe_free(int pool, void *ptr);
extern void *memset(void *s, int c, unsigned n);
extern void func_4ee100(ENTITY *en, int n);
extern void func_4edf10(ENTITY *en, int n);
extern void func_4ee610(ENTITY *en);
extern void (*data_8dba38)(ENTITY *en);
extern void (*data_8dba84)(ENTITY *en);
extern void (*data_8db9ec)(ENTITY *en);

// FUNCTION: 0x4eb230
void func_4eb230(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 0x10);
	safe_free(get_game_memory_pool(0x2a), data);
	func_4ee610(en);
}

// FUNCTION: 0x4eb260
void func_4eb260(void)
{
	data_8dba38 = func_4eb230;
	data_8dba84 = func_4eb230;
	data_8db9ec = func_4eb230;
}
