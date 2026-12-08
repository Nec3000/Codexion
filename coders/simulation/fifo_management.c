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
