/* Object 489: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

extern int func_4eff40(void);
extern void func_4ee6f0(int n, ...);
extern void func_4f0150(void);
extern void func_4f0290(void);
extern void (*data_8e080c)(void);

// FUNCTION: 0x4f19e0
void func_4f19e0(void)
{
	int x;

	x = func_4eff40();
	func_4ee6f0(7, x, x);
	func_4f0150();
	func_4f0290();
}

// FUNCTION: 0x4f1a00
void func_4f1a00(void)
{
	data_8e080c = func_4f19e0;
}
