#include "../codex.h"

void	coding_loop(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (!is_sim_finished(coder->store))
	{

	}
}
void	action(t_coder *coder, int action)
{
	if (action == COMPILE)
	{
		print_log(coder, COMPILE_LOG);
	}
	if (action == DEBUG)
	{
		print_log(coder, DEBUG_LOG);
		usleep(coder->store->time_to_debug * 1000);
	}
	if (action == REFACTOR)
	{
		print_log(coder, REFACTOR_LOG);
		usleep(coder->store->time_to_refactor * 1000);
	}
}