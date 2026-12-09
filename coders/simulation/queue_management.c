#include "../codex.h"

static void	remove_from_queue(t_coder *coder)
{
	t_coder	*aux;

	aux = coder->store->first;
	if (coder == aux)
		coder->store->first = coder->next;
	else
	{
		while (aux->next != coder)
			aux = aux->next;
		aux->next = coder->next ;
	}
	coder->next = NULL;
}

static int	priority(t_coder *c1, t_coder *c2)
{
	t_coder	*aux;

	aux = c1->store->first;
	while (aux != c1)
	{
		if (aux == c2)
			break;
		aux = aux->next;
	}
	return (aux == c1);
}
static int	is_dongle_free(t_dongler *d, t_store *store)
{
	int	res;

	pthread_mutex_lock(&d->lock);
	res = !d->is_active
		&& get_time_in_ms() - d->cooldown >= store->dongle_cooldown;
	pthread_mutex_unlock(&d->lock);
	return (res);
}

static int	can_compile(t_coder *c)
{
	t_dongler		*ds;
	unsigned char	n;

	n = c->store->number_of_coders;
	ds = c->store->donglers;
	return (is_dongle_free(&ds[c->id - 1], c->store)
		&& is_dongle_free(&ds[c->id % n], c->store));
}
static int	check_turn(t_coder *coder)
{
	t_coder			*left;
	t_coder			*right;
	unsigned char	i;
	unsigned char	n;

	n = coder->store->number_of_coders;
	i = coder->id - 1;
	left = &coder->store->coders[(i + n - 1) % n];
	right = &coder->store->coders[(i + 1) % n];
	if (!priority(coder, right) && can_compile(right))
		return (0);
	if (!priority(coder, left) && can_compile(left))
		return (0);
	return (1);
}

static void	wait_queue(t_store *store)
{
	struct timespec	ts;
	long long		ms;

	ms = get_time_in_ms() + 2;
	ts.tv_sec = ms / 1000;
	ts.tv_nsec = (ms % 1000) * 1000000L;
	pthread_cond_timedwait(&store->queue, &store->scheduler, &ts);
}

void	manage_queue(t_coder *coder)
{
	pthread_mutex_lock(&coder->store->scheduler);
	if (is_sim_finished(coder->store))
	{
		pthread_mutex_unlock(&coder->store->scheduler);
		return ;
	}
	if (coder->store->scheduler_type == FIFO)
		add_to_fifo(coder);
	else
		add_to_priority_queue(coder);
	while (!is_sim_finished(coder->store))
	{
		if (check_turn(coder) && take_dongles(coder))
			break;
		wait_queue(coder->store);
	}
	remove_from_queue(coder);
	pthread_mutex_unlock(&coder->store->scheduler);
}