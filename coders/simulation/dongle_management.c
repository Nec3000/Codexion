#include "../codex.h"

void	drop_donglers(t_coder *coder)
{
	t_dongler	*left;
	t_dongler	*right;
	long long	curr;
	t_store		*store;

	store = coder->store;
	left = &store->donglers[coder->id - 1];
	right = &store->donglers[coder->id % store->number_of_coders];
	curr = get_time_in_ms();
	left->cooldown = curr;
	pthread_mutex_unlock(&left->lock);
	right->cooldown = curr;
	pthread_mutex_unlock(&right->lock);
	pthread_mutex_lock(&store->scheduler);
	pthread_cond_broadcast(&store->queue);
	pthread_mutex_unlock(&store->scheduler);
}

static int	try_dongle(t_dongler *dongler, t_store *store)
{
	pthread_mutex_lock(&dongler->lock);
	if (get_time_in_ms() - dongler->cooldown >= store->dongle_cooldown)
		return (1);
	pthread_mutex_unlock(&dongler->lock);
	return (0);
}

int	take_dongles(t_coder *coder)
{
	t_dongler		*ds;
	unsigned char	n;

	n = coder->store->number_of_coders;
	ds = coder->store->donglers;
	if (try_dongle(&ds[(coder->id - 1)], coder->store))
	{
		if (n != 1 && try_dongle(&ds[(coder->id) % n], coder->store))
		{
			print_log(coder, DONGLE_LOG);
			print_log(coder, DONGLE_LOG);
			return (1);
		}
		pthread_mutex_unlock(&ds[coder->id - 1].lock);
	}
	return (0);
}
