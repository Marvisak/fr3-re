/* Entity system, gp_creat.c (our name, after FR2's file layout). Names from FR2's pattern; type 11 is FR3-only (unknown).
   FR2 names the create/destroy functions plain create_entity_fn/destroy_entity_fn (static); ours carry the type so match.py can tell them apart. */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern int get_game_memory_pool(int pool);
extern void *safe_malloc_aligned_memory(int pool, int size, int align);
extern void safe_free(int pool, void *ptr);
extern void *memset(void *s, int c, unsigned n);
extern ENTITY *func_4ee5d0(int type);
extern void initialise_gameplay_entity(ENTITY *en);
extern ENTITY *(*data_8db8ec)(int type, void *data);

// FUNCTION: 0x4f05f0
ENTITY *create_gameplay_entity_fn(int type, void *data)
{
	ENTITY *en;

	en = func_4ee5d0(type);
	if (en)
	{
		en->type = type;
		en->data = safe_malloc_aligned_memory(get_game_memory_pool(0x24), 0x368, 0);
		memset(en->data, 0, 0x368);
		initialise_gameplay_entity(en);
	}
	return en;
}

// FUNCTION: 0x4f0640
void overload_gameplay_create_functions(void)
{
	data_8db8ec = create_gameplay_entity_fn;
}
