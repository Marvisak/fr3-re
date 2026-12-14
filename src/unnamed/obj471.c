/* Object 471: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern void *memset(void *s, int c, unsigned n);
extern void func_4ee3c0(int flag);
extern void func_4edd50(ENTITY *en, int k, void *v, int x);
extern void *func_4eb3c0(void);
extern void *data_8db79c;

// FUNCTION: 0x4ef100
void func_4ef100(ENTITY *en)
{
	func_4ee3c0(0);
	memset((char *)en->data + 0x38, 0, 0x8);
	func_4edd50(en, 0x17, func_4eb3c0(), 0);
	func_4edd50(en, 0x19, data_8db79c, 0);
	func_4ee3c0(1);
}
