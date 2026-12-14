/* gp_updt.c (our file name, after FR2's layout): gameplay entity update: per-frame message, then sort and process the message list. Registers itself in the per-type update table at 0x8e07f0. */

#define NULL ((void *)0)

extern int get_gameplay_entity(void);
extern void notify_entity(int n, ...);
extern void sort_gameplay_message_list(void);
extern void process_gameplay_message_list(void);
extern void (*data_8e080c)(void);

// FUNCTION: 0x4f19e0
void update_gameplay_entity_fn(void)
{
	int x;

	x = get_gameplay_entity();
	notify_entity(7, x, x);
	sort_gameplay_message_list();
	process_gameplay_message_list();
}

// FUNCTION: 0x4f1a00
void overload_gameplay_update_functions(void)
{
	data_8e080c = update_gameplay_entity_fn;
}
