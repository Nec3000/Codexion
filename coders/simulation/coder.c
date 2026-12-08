#include "../codex.h"

void	coding_loop(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (!is_sim_finished(coder->store))
	{
		if (coder->store->scheduler_type == FIFO)
			add_to_fifo(coder);
		else
			add_to_qeue(coder);
		action(coder, COMPILE);
		action(coder, DEBUG);
		action(coder, REFACTOR);
	}
}

void	update_finished(t_coder *coder)
{
	coder->n_compiles++;
	if (coder->n_compiles == coder->store->number_of_compiles_required)
	{
		pthread_mutex_lock(&coder->store->finish_info);
		coder->store->n_finished++;
		pthread_mutex_unlock(&coder->store->finish_info);
	}
}

void	action(t_coder *coder, int action)
{
	if (is_sim_finished(coder->store))

	if (action == COMPILE)
	{
		coder->last_compile_start = get_time_in_ms();
		take_dongles(coder);
		print_log(coder, COMPILE_LOG);
		usleep(coder->store->time_to_compile * 1000);
		drop_donglers(coder);
		update_finished(coder);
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
