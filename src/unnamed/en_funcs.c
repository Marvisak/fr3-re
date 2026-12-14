/* entity function tables (FR2 en_funcs.c names); one overload_X_functions per type, in type order. */

#define NULL ((void *)0)

extern void func_4ed6f0(void);
extern void func_4ed9a0(void);
extern void func_4ed880(void);
extern void func_4ed8a0(void);
extern void func_4edcc0(void);
extern void func_4ee3f0(void);
extern void overload_action_functions(void);
extern void overload_camera_functions(void);
extern void func_4df600(void);
extern void overload_director_functions(void);
extern void func_4e6290(void);
extern void overload_gameplay_functions(void);
extern void overload_ghost_functions(void);
extern void overload_mounting_functions(void);
extern void overload_obstacle_functions(void);
extern void overload_type11_functions(void);
extern void func_4ebed0(void);
extern void overload_sound_effect_functions(void);
extern void overload_team_functions(void);
extern void overload_timer_functions(void);
extern void overload_track_functions(void);
extern void func_4d1e80(void);
extern void overload_world_functions(void);

// FUNCTION: 0x4eda70
void initialise_entity_functions(void)
{
	func_4ed6f0();
	func_4ed9a0();
	func_4ed880();
	func_4ed8a0();
	func_4edcc0();
	func_4ee3f0();
	overload_action_functions();
	overload_camera_functions();
	func_4df600();
	overload_director_functions();
	func_4e6290();
	overload_gameplay_functions();
	overload_ghost_functions();
	overload_mounting_functions();
	overload_obstacle_functions();
	overload_type11_functions();
	func_4ebed0();
	overload_sound_effect_functions();
	overload_team_functions();
	overload_timer_functions();
	overload_track_functions();
	func_4d1e80();
	overload_world_functions();
}

// FUNCTION: 0x4edaf0
void reinitialise_entity_functions(void)
{
	initialise_entity_functions();
}

// FUNCTION: 0x4edb00
void deinitialise_entity_functions(void)
{
}
