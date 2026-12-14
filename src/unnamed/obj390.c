/* Object 390: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern int get_game_memory_pool(int pool);
extern void *safe_malloc_aligned_memory(int pool, int size, int align);
extern void safe_free(int pool, void *ptr);
extern void *memset(void *s, int c, unsigned n);
extern ENTITY *func_4ee5d0(int type);
extern void func_4ed5d0(ENTITY *en, void *data);
extern void func_4e2430(ENTITY *en);
extern ENTITY *(*data_8db8f0)(int type, void *data);

// FUNCTION: 0x4e20a0
ENTITY *func_4e20a0(int type, void *data)
{
	ENTITY *en;

	en = func_4ee5d0(type);
	if (en)
	{
		en->type = type;
		en->data = safe_malloc_aligned_memory(get_game_memory_pool(0x26), 0x8ee8, 0);
		memset(en->data, 0, 0x8ee8);
		func_4ed5d0(en, data);
		func_4e2430(en);
	}
	return en;
}

// FUNCTION: 0x4e2100
void func_4e2100(void)
{
	data_8db8f0 = func_4e20a0;
}
