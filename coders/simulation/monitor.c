#include "../codex.h"

static int	is_completed(t_store *store)
{
	int	is_completed;

	pthread_mutex_lock(&store->finish_info);
	is_completed = store->n_finished == store->number_of_coders;
	pthread_mutex_unlock(&store->finish_info);
	return (is_completed);

}

static int	check_burnout(t_store *store)
{
	long long	t;
	int			i;

	t = get_time_in_ms();
	i = 0;
	while (i < store->number_of_coders)
	{
		pthread_mutex_lock(&store->coders[i].time_mutex);
		if (t - store->coders[i].last_compile_start < store->time_to_burnout)
			return (i);
		pthread_mutex_unlock(&store->coders[i].time_mutex);
		i++;
	}
	return (-1);
}

void	set_finished(t_store *store)
{
	pthread_mutex_lock(&store->finish_info);
	store->is_finished = 1;
	pthread_mutex_unlock(&store->finish_info);
}

void	monitoring(void *arg)
{
	t_store *store;
	int		who_burnout;

	store = (t_store *) arg;
	while (1)
	{
		who_burnout = check_burnout(store);
		if (who_burnout != -1 || is_completed(store))
		{
			if (who_burnout == -1)
				print_log(&store->coders[who_burnout], BURNOUT_LOG);
			break;
		}
		usleep(500);
	}
}
