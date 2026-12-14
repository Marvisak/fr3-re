/* Entity system, tk_dstry.c (our name, after FR2's file layout). Names from FR2's pattern; type 11 is FR3-only (unknown).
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
extern void (*data_8dba00)(ENTITY *en);
extern void (*data_8dba4c)(ENTITY *en);
extern void (*data_8dba98)(ENTITY *en);

// FUNCTION: 0x4efbc0
void destroy_track_entity_fn(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4edf10(en, 0x18);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x30), data);
	func_4ee610(en);
}

// FUNCTION: 0x4efc00
void overload_track_destroy_functions(void)
{
	data_8dba00 = destroy_track_entity_fn;
	data_8dba4c = destroy_track_entity_fn;
	data_8dba98 = destroy_track_entity_fn;
}
