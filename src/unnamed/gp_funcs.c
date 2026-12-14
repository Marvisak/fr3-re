/* Object 484: small function(s) at 0x4f06e0; original names and file unknown (names are addresses). */

extern void overload_gameplay_create_functions(void);
extern void overload_gameplay_destroy_functions(void);
extern void func_4f08d0(void);
extern void overload_gameplay_update_functions(void);

// FUNCTION: 0x4f06e0
void overload_gameplay_functions(void)
{
	overload_gameplay_create_functions();
	overload_gameplay_destroy_functions();
	func_4f08d0();
	overload_gameplay_update_functions();
}
