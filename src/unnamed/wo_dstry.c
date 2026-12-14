/* world entity destruction (wo_dstry.c in FR2's layout; our file name).  */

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
extern void func_4ed9e0(ENTITY *en);
extern void func_4ed9f0(ENTITY *en, int n);
extern void (*destroy_table_8db9c0[])(ENTITY *en);
extern void (*destroy_entity_family_functions[])(ENTITY *en);
extern void (*destroy_table_8dba58[])(ENTITY *en);

// FUNCTION: 0x4d2290
void destroy_world_entity_fn(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 0xd);
	func_4ee100(en, 0x19);
	func_4ee100(en, 0x12);
	func_4ee100(en, 0x16);
	safe_free(get_game_memory_pool(0x32), data);
	func_4ee610(en);
}

// FUNCTION: 0x4d22f0
void destroy_world_entity_family_fn(ENTITY *en)
{
	func_4ed9f0(en, 0xd);
	func_4ed9f0(en, 0x12);
	func_4ed9f0(en, 0x19);
	func_4ed9f0(en, 0x16);
	func_4ed9e0(en);
}

// FUNCTION: 0x4d2330
void overload_world_destroy_functions(void)
{
	destroy_table_8db9c0[18] = destroy_world_entity_fn;
	destroy_entity_family_functions[18] = destroy_world_entity_family_fn;
	destroy_table_8dba58[18] = destroy_world_entity_fn;
}
