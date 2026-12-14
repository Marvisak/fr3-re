/* Object 366: original names and file unknown (names are addresses). */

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
extern void (*data_8dba34)(ENTITY *en);
extern void (*data_8dba80)(ENTITY *en);
extern void (*data_8db9e8)(ENTITY *en);

// FUNCTION: 0x4d99c0
void func_4d99c0(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 0xc);
	func_4edf10(en, 0x10);
	func_4edf10(en, 0xc);
	func_4edf10(en, 0x11);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x28), data);
	func_4ee610(en);
}

// FUNCTION: 0x4d9a20
void func_4d9a20(void)
{
	data_8dba34 = func_4d99c0;
	data_8dba80 = func_4d99c0;
	data_8db9e8 = func_4d99c0;
}
