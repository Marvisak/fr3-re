/* Object 485: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern void *memset(void *s, int c, unsigned n);
extern void func_4ee3c0(int flag);
extern void func_4edd50(ENTITY *en, int k, void *v, int x);
extern void *func_4d2640(void);
extern void *data_8db79c;

// FUNCTION: 0x4f0700
void func_4f0700(ENTITY *en)
{
	func_4ee3c0(0);
	memset((char *)en->data + 0x18, 0, 0x350);
	func_4edd50(en, 0xd, func_4d2640(), 0);
	func_4edd50(en, 0x19, data_8db79c, 0);
	func_4ee3c0(1);
}
