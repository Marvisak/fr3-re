/* A 64-bit counter difference (end - start) as a floating-point value, probably for timing with RDTSC. Original
   range 0x40afb0-0x40b00a; file name unknown, names are ours. Nothing calls it and nothing writes the counters in
   the retail build: the code that filled them in was removed. */

typedef struct COUNTER64
{
	unsigned int low;
	unsigned int high;
} COUNTER64;

COUNTER64 timer_start_count = { 0, 0 };
COUNTER64 timer_end_count = { 0, 0 };

// FUNCTION: 0x40afb0
double get_timer_elapsed_count(void)
{
	double start, end;

	start = timer_start_count.high * 4294967296.0 + timer_start_count.low;
	end = timer_end_count.high * 4294967296.0 + timer_end_count.low;
	return end - start;
}
