/* Entity system, t11_dstry.c (our name, after FR2's file layout). Names from FR2's pattern; type 11 is FR3-only (unknown).
   FR2 names the create/destroy functions plain create_entity_fn/destroy_entity_fn (static); ours carry the type so match.py can tell them apart. */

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
void destroy_type11_entity_fn(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 0x10);
	safe_free(get_game_memory_pool(0x2a), data);
	func_4ee610(en);
}

// FUNCTION: 0x4eb260
void overload_type11_destroy_functions(void)
{
	data_8dba38 = destroy_type11_entity_fn;
	data_8dba84 = destroy_type11_entity_fn;
	data_8db9ec = destroy_type11_entity_fn;
}
