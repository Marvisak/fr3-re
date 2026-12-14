/* Entity system start-up and shut-down, en_main.c (our names; FR3-only file name unknown).
   Each one ends in the matching en_msgs.c function (FR2 names). */

#define NULL ((void *)0)

extern void func_4ee550(void);
extern void initialise_entity_functions(void);
extern void func_4eda70(void);
extern void func_4ee920(void);
extern void func_4edb10(void);
extern void initialise_entity_message_responses(void);
extern void func_4ee580(void);
extern void reinitialise_entity_functions(void);
extern void deinitialise_entity_functions(void);
extern void func_4edaf0(void);
extern void reinitialise_entity_message_responses(void);
extern void func_4ee590(void);
extern void func_4edb00(void);
extern void func_4ee970(void);
extern void func_4edb60(void);
extern void deinitialise_entity_message_responses(void);

// FUNCTION: 0x4ee680
void initialise_entity_system(void)
{
	func_4ee550();
	initialise_entity_functions();
	func_4eda70();
	func_4ee920();
	func_4edb10();
	initialise_entity_message_responses();
}

// FUNCTION: 0x4ee6a0
void reinitialise_entity_system(void)
{
	func_4ee580();
	reinitialise_entity_functions();
	func_4edaf0();
	reinitialise_entity_message_responses();
}

// FUNCTION: 0x4ee6c0
void deinitialise_entity_system(void)
{
	func_4ee590();
	deinitialise_entity_functions();
	func_4edb00();
	func_4ee970();
	func_4edb60();
	deinitialise_entity_message_responses();
}
