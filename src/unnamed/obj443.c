/* Object 443: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern void *memset(void *s, int c, unsigned n);
extern void func_4ee3c0(int flag);
extern void func_4edd50(ENTITY *en, int k, void *v, int x);
extern void *func_4eefe0(void);
extern void *data_8db784;

// FUNCTION: 0x4ed290
void func_4ed290(ENTITY *en)
{
	func_4ee3c0(0);
	memset((char *)en->data + 0x18, 0, 0x70);
	func_4edd50(en, 2, func_4eefe0(), 0);
	func_4ee3c0(1);
}

// FUNCTION: 0x4ed2e0
void func_4ed2e0(ENTITY *en)
{
	func_4edd50(en, 0x19, data_8db784, 0);
}
