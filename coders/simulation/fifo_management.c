#include "../codex.h"

void	add_to_fifo(t_coder *coder)
{
	t_coder	*aux;

	pthread_mutex_lock(&coder->store->scheduler);
	aux = coder->store->first;
	if (!aux)
		coder->store->first = coder;
	else
	{
		while(aux->next)
			aux = aux->next;
		aux->next = coder;
	}
	pthread_mutex_unlock(&coder->store->scheduler);
}

void	remove_from_fifo(t_store *store)
{
	t_coder *aux;

	pthread_mutex_lock(&store->scheduler);
	aux = store->first->next;
	store->first->next = NULL;
	store->first = aux;
	pthread_mutex_unlock(&store->scheduler);
}

int	check_turn(t_coder *coder)
{
	t_coder	*cs;

	pthread_mutex_lock(&coder->store->scheduler);
	cs = coder->store->coders;
	if (priority(coder, &cs[coder->id - 1 % coder->store->number_of_coders]))
		return (pthread_mutex_unlock(&coder->store->scheduler), 0);
	if (priority(coder, &cs[coder->id + 1 % coder->store->number_of_coders]))
		return (pthread_mutex_unlock(&coder->store->scheduler), 0);
	pthread_mutex_unlock(&coder->store->scheduler);
	return (1);
}

void	manage_fifo(t_coder *coder)
{
	add_to_fifo(coder);
	while (!is_sim_finished(&coder->store))
	{
		pthread_cond_wait(&coder->store->queue, &coder->store->scheduler);
		if (check_turn(coder) && take_dongles(coder))
			break;
	}
	remove_from_fifo(coder);
}
