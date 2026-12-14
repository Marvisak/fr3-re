/* Entity system, world.c (our name, after FR2's file layout). Names from FR2's pattern; type 11 is FR3-only (unknown).
   FR2 names the create/destroy functions plain create_entity_fn/destroy_entity_fn (static); ours carry the type so match.py can tell them apart. */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern ENTITY *create_entity(int type, ...);
extern void (*destroy_entity_family_functions[])(ENTITY *en);
extern ENTITY *world_entity;
void set_world_entity(ENTITY *en);

// FUNCTION: 0x4d2600
void create_world_entity(void)
{
	set_world_entity(create_entity(0x12, 2));
}

// FUNCTION: 0x4d2620
void destroy_world_entity(void)
{
	destroy_entity_family_functions[world_entity->type](world_entity);
	set_world_entity(NULL);
}

// FUNCTION: 0x4d2640
ENTITY *get_world_entity(void)
{
	return world_entity;
}

// FUNCTION: 0x4d2650
void set_world_entity(ENTITY *en)
{
	world_entity = en;
}
