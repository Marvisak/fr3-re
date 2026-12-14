/* Object 475: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern int get_game_memory_pool(int pool);
extern void *safe_malloc_aligned_memory(int pool, int size, int align);
extern void safe_free(int pool, void *ptr);
extern void *memset(void *s, int c, unsigned n);
extern ENTITY *func_4ee5d0(int type);
extern void func_4efc40(ENTITY *en);
extern ENTITY *(*data_8db910)(int type, void *data);

// FUNCTION: 0x4efb60
ENTITY *func_4efb60(int type, void *data)
{
	ENTITY *en;

	en = func_4ee5d0(type);
	if (en)
	{
		en->type = type;
		en->data = safe_malloc_aligned_memory(get_game_memory_pool(0x30), 0x48, 0);
		memset(en->data, 0, 0x48);
		func_4efc40(en);
	}
	return en;
}

// FUNCTION: 0x4efbb0
void func_4efbb0(void)
{
	data_8db910 = func_4efb60;
}
