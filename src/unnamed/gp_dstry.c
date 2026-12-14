/* gameplay entity destruction (gp_dstry.c in FR2's layout; our file name).  */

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

// FUNCTION: 0x4f0650
void destroy_gameplay_entity_fn(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4edf10(en, 0xd);
	func_4edf10(en, 0x19);
	safe_free(get_game_memory_pool(0x24), data);
	func_4ee610(en);
}

// FUNCTION: 0x4f0690
void destroy_gameplay_entity_family_fn(ENTITY *en)
{
	func_4ed9e0(en);
}

// FUNCTION: 0x4f06a0
void kill_gameplay_entity_fn(ENTITY *en)
{
}

// FUNCTION: 0x4f06b0
void overload_gameplay_destroy_functions(void)
{
	destroy_table_8db9c0[7] = destroy_gameplay_entity_fn;
	destroy_entity_family_functions[7] = destroy_gameplay_entity_family_fn;
	destroy_table_8dba58[7] = kill_gameplay_entity_fn;
}
