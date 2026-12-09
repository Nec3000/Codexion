#include "../codex.h"

void	print_log(t_coder *coder, char *msg)
{
	pthread_mutex_lock(&coder->store->printer);
	if (!is_sim_finished(coder->store))
		printf(msg, get_time_passed(coder->store), coder->id);
	pthread_mutex_unlock(&coder->store->printer);
}