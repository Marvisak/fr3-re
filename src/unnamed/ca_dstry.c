/* camera entity destruction (ca_dstry.c in FR2's layout; our file name).  */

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
extern void func_4d3060(ENTITY *en);

// FUNCTION: 0x4d2bf0
void destroy_camera_entity_fn(ENTITY *en)
{
	void *data;

	data = en->data;
	func_4ee100(en, 3);
	func_4edf10(en, 8);
	func_4edf10(en, 9);
	func_4edf10(en, 7);
	func_4edf10(en, 0x19);
	func_4d3060(en);
	safe_free(get_game_memory_pool(0x20), data);
	func_4ee610(en);
}

// FUNCTION: 0x4d2c60
void destroy_camera_entity_family_fn(ENTITY *en)
{
	func_4ed9f0(en, 3);
	func_4ed9e0(en);
}

// FUNCTION: 0x4d2c80
void kill_camera_entity_fn(ENTITY *en)
{
}

// FUNCTION: 0x4d2c90
void overload_camera_destroy_functions(void)
{
	destroy_table_8db9c0[3] = destroy_camera_entity_fn;
	destroy_entity_family_functions[3] = destroy_camera_entity_family_fn;
	destroy_table_8dba58[3] = kill_camera_entity_fn;
}
