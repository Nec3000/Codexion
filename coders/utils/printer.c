#include "../codex.h"

void	print_log(t_coder *coder, char *msg)
{
	pthread_mutex_lock(&coder->store->printer);
	printf(msg, get_time_in_ms() - coder->store->start_time, coder->id);
	pthread_mutex_unlock(&coder->store->printer);
}