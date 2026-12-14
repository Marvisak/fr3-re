/* Object 469: original names and file unknown (names are addresses). */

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
extern void (*data_8dba48)(ENTITY *en);
extern void (*data_8dba94)(ENTITY *en);
extern void (*data_8db9fc)(ENTITY *en);

// FUNCTION: 0x4ef060
void func_4ef060(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 0x18);
	func_4ee100(en, 0x2);
	func_4ee100(en, 0xf);
	func_4edf10(en, 0x17);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x2f), data);
	func_4ee610(en);
}

// FUNCTION: 0x4ef0c0
void func_4ef0c0(void)
{
	data_8dba48 = func_4ef060;
	data_8dba94 = func_4ef060;
	data_8db9fc = func_4ef060;
}
