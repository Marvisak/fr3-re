/* Object 467: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern ENTITY *func_4ed720(int type, ...);
extern void (*data_8dba0c[])(ENTITY *en);
extern ENTITY *data_8e10b0;
void func_4eefd0(ENTITY *en);
extern void func_4eadb0(void);
extern void func_4eae80(void);

// FUNCTION: 0x4eef90
ENTITY *func_4eef90(void)
{
	ENTITY *en;

	en = func_4ed720(0xf, 2);
	func_4eefd0(en);
	func_4eadb0();
	return en;
}

// FUNCTION: 0x4eefb0
void func_4eefb0(void)
{
	data_8dba0c[data_8e10b0->type](data_8e10b0);
	func_4eae80();
	func_4eefd0(NULL);
}

// FUNCTION: 0x4eefd0
void func_4eefd0(ENTITY *en)
{
	data_8e10b0 = en;
}

// FUNCTION: 0x4eefe0
ENTITY *func_4eefe0(void)
{
	return data_8e10b0;
}
