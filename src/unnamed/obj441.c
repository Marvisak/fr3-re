/* Object 441: original names and file unknown (names are addresses). */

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
extern void (*data_8db9c8)(ENTITY *en);
extern void (*data_8dba14)(ENTITY *en);
extern void (*data_8dba60)(ENTITY *en);

// FUNCTION: 0x4ed210
void func_4ed210(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4edf10(en, 0x2);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x1f), data);
	func_4ee610(en);
}

// FUNCTION: 0x4ed250
void func_4ed250(void)
{
	data_8db9c8 = func_4ed210;
	data_8dba14 = func_4ed210;
	data_8dba60 = func_4ed210;
}
