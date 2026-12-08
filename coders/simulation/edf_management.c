#include "../codex.h"


static int	check_place(t_coder *aux, t_coder *coder)
{
	return (aux->next->last_compile_start > coder->last_compile_start);
}

void	add_to_queue(t_coder *coder)
{
	t_coder	*aux;

	pthread_mutex_lock(&coder->store->scheduler);
	aux = coder->store->first;
	if (!aux)
		coder->store->first = coder;
	while (aux->next && check_place(aux, coder))
		aux = aux->next;
	coder->next = aux->next;
	aux->next = coder;
	pthread_mutex_unlock(&coder->store->scheduler);
}

void	manage_fifo(t_coder *coder)
{
	unsigned char	id;

	id = coder->id
	pthread_mutex_lock(&coder->store->scheduler);
	add_to_fifo(coder);
	pthread_mutex_lock(&coder->store->scheduler);

}