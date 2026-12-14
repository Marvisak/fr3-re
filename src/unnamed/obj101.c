/* Object 101: small function(s) at 0x433be0; original names and file unknown (names are addresses). */

typedef struct { char pad[0x4c]; int x4c; char pad2[0x78 - 0x50]; int x78; } OBJ_101;
extern int func_432fa0(OBJ_101 *p);

// FUNCTION: 0x433be0
int func_433be0(OBJ_101 *p)
{
	p->x4c = 0;
	p->x78 = func_432fa0(p);
	return 1;
}
