/* Original names and file unknown (names are addresses). */

#define NULL ((void *)0)

extern int data_58f684;
extern int data_58f688;
extern void add_shutdown_function(void (*fn)(void));
extern void func_40f510(void);
extern void func_44dde0(void);
extern void func_436f60(void);
extern void func_43f410(void);
extern void func_438310(void);
extern void func_44e0b0(void);
extern void func_44ad50(void);
extern void func_44d6e0(void);
extern void func_45ce10(void);
extern void func_44de20(void);
extern void func_427780(void);
extern void func_428410(void);
extern void func_44add0(void);
void func_436170(void);

// FUNCTION: 0x4360e0
int func_4360e0(void)
{
	return data_58f684;
}

// FUNCTION: 0x4360f0
float func_4360f0(void *p)
{
	return *(float *)((char *)p + 0xc0);
}

// FUNCTION: 0x436100
float func_436100(void *p)
{
	return *(float *)((char *)p + 0xc4);
}

// FUNCTION: 0x436110
int func_436110(void *p)
{
	return *(int *)((char *)p + 0x54);
}
