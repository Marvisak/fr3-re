/* Object 86: original names and file unknown (names are addresses). */

#define NULL ((void *)0)

extern double sin(double x);
extern double cos(double x);
#pragma intrinsic(sin, cos)

// FUNCTION: 0x42ce20
void func_42ce20(float angle, float *s, float *c)
{
	*s = sin(angle);
	*c = cos(angle);
}
