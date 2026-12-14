/* Object 476: original names and file unknown (names are addresses). */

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
extern void (*data_8dba00)(ENTITY *en);
extern void (*data_8dba4c)(ENTITY *en);
extern void (*data_8dba98)(ENTITY *en);

// FUNCTION: 0x4efbc0
void func_4efbc0(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4edf10(en, 0x18);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x30), data);
	func_4ee610(en);
}

// FUNCTION: 0x4efc00
void func_4efc00(void)
{
	data_8dba00 = func_4efbc0;
	data_8dba4c = func_4efbc0;
	data_8dba98 = func_4efbc0;
}
