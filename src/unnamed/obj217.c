/* Object 217: small function(s) at 0x48b710; original names and file unknown (names are addresses). */

extern void (*data_8c8780[])(void);

// FUNCTION: 0x48b710
void func_48b710(void)
{
}

// FUNCTION: 0x48b720
void func_48b720(int i)
{
	data_8c8780[i] = func_48b710;
}
