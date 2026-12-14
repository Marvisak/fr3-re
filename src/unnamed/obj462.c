/* Object 462: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern int get_game_memory_pool(int pool);
extern void *safe_malloc_aligned_memory(int pool, int size, int align);
extern void safe_free(int pool, void *ptr);
extern void *memset(void *s, int c, unsigned n);
extern char (*data_8e10a0)[64];
extern void func_4eea50(void);
extern void func_4eeaf0(void);
extern void func_4eee50(void);
extern void func_4eef80(void);

// FUNCTION: 0x4eeb20
void func_4eeb20(void)
{
}

// FUNCTION: 0x4eeb30
void func_4eeb30(void)
{
	safe_free(get_game_memory_pool(0x2e), data_8e10a0);
	data_8e10a0 = NULL;
}

// FUNCTION: 0x4eeb50
void *func_4eeb50(ENTITY *en)
{
	return data_8e10a0[FIELD(en->data, 0x2c, int)];
}

// FUNCTION: 0x4eeb70
void *func_4eeb70(ENTITY *en)
{
	return func_4eeb50(en);
}

// FUNCTION: 0x4eeb80
void func_4eeb80(void)
{
	func_4eea50();
	func_4eeaf0();
	func_4eee50();
	func_4eef80();
}
