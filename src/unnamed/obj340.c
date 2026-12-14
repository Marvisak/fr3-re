/* Object 340: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

typedef struct { int type; void *data; } ENTITY;
#define FIELD(p, off, T) (*(T *)((char *)(p) + (off)))
extern ENTITY *func_4ed720(int type, ...);
extern void (*data_8dba0c[])(ENTITY *en);
extern ENTITY *data_592178;
void func_4d2650(ENTITY *en);

// FUNCTION: 0x4d2600
void func_4d2600(void)
{
	func_4d2650(func_4ed720(0x12, 2));
}

// FUNCTION: 0x4d2620
void func_4d2620(void)
{
	data_8dba0c[data_592178->type](data_592178);
	func_4d2650(NULL);
}

// FUNCTION: 0x4d2640
ENTITY *func_4d2640(void)
{
	return data_592178;
}

// FUNCTION: 0x4d2650
void func_4d2650(ENTITY *en)
{
	data_592178 = en;
}
