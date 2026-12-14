/* Object 426: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern void *memset(void *s, int c, unsigned n);
extern void func_4ee3c0(int flag);

// FUNCTION: 0x4eb290
void func_4eb290(ENTITY *en)
{
	func_4ee3c0(0);
	memset((char *)en->data + 8, 0, 12);
	func_4ee3c0(1);
}
