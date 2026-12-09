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

static int	check_turn(t_coder *coder)
{
	t_coder	*cs;
	unsigned char	i;
	unsigned char	n;

	n = coder->store->number_of_coders;
	cs = coder->store->coders;
	i = coder->id - 1;
	if (!priority(coder, &cs[(i - 1) % n]))
		return (0);
	if (!priority(coder, &cs[(i + 1) % n]))
		return (0);
	return (1);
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
		pthread_cond_wait(&coder->store->queue, &coder->store->scheduler);
	}
	remove_from_queue(coder);
	pthread_mutex_unlock(&coder->store->scheduler);
}