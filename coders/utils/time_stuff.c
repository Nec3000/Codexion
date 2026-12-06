#include "../codex.h"


long long	get_time_in_ms(void)
{
	struct timeval	t;

	gettimeofday(&t, NULL);
	return (t.tv_sec * 100 + t.tv_usec / 1000);
}