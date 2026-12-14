/* tm_updt.c (our file name, after FR2's layout): team entity update (empty). Registers itself in the per-type update table at 0x8e07f0. */

extern void (*data_8e0828)(void);

// FUNCTION: 0x4eef70
void update_team_entity_fn(void)
{
}

// FUNCTION: 0x4eef80
void overload_team_update_functions(void)
{
	data_8e0828 = update_team_entity_fn;
}
