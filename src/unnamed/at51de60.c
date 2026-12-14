/* calls one function in each database object (db_*.c) in turn. */

#define NULL ((void *)0)

extern void func_51df00(void);
extern void func_51e660(void);
extern void initialise_brake_database(void);
extern void deinitialise_brake_database(void);
extern void func_51f090(void);
extern void func_51f830(void);
extern void initialise_competition_database(void);
extern void deinitialise_competition_database(void);
extern void func_5200b0(void);
extern void func_520350(void);
extern void func_520930(void);
extern void func_520c30(void);
extern void initialise_engine_database(void);
extern void deinitialise_engine_database(void);
extern void initialise_gameplay_database(void);
extern void deinitialise_gameplay_database(void);
extern void initialise_gearbox_database(void);
extern void deinitialise_gearbox_database(void);
extern void initialise_material_database(void);
extern void deinitialise_material_database(void);
extern void func_521e50(void);
extern void func_5223e0(void);
extern void func_522760(void);
extern void func_522d10(void);
extern void func_523150(void);
extern void func_523470(void);
extern void func_5236c0(void);
extern void func_523d30(void);
extern void func_524030(void);

// FUNCTION: 0x51de60
void func_51de60(void)
{
	func_51df00();
	initialise_brake_database();
	func_5200b0();
	func_520930();
	initialise_engine_database();
	initialise_gearbox_database();
	func_521e50();
	func_522760();
	initialise_material_database();
	func_523150();
	func_5236c0();
	initialise_gameplay_database();
	func_51f090();
	initialise_competition_database();
	func_523d30();
}

// FUNCTION: 0x51deb0
void func_51deb0(void)
{
	func_524030();
	func_51f830();
	deinitialise_gameplay_database();
	func_523470();
	deinitialise_material_database();
	deinitialise_competition_database();
	func_522d10();
	func_5223e0();
	deinitialise_gearbox_database();
	deinitialise_engine_database();
	func_520c30();
	func_520350();
	func_51e660();
	deinitialise_brake_database();
}
