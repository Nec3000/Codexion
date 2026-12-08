#include "../codex.h"

void	free_store(t_store *store)
{
	if (store->coders)
		free(store->coders);
	if (store->donglers)
		free(store->donglers);
	free(store);
}

int	is_sim_finished(t_store *store)
{
	int	res;

	pthread_mutex_lock(&store->finish_info);
	res = store->is_finished;
	pthread_mutex_unlock(&store->finish_info);
	return (res);
}

int	priority(t_coder *c1, t_coder *c2)
{
	t_coder	*aux;

	pthread_mutex_lock(&c1->store->scheduler);
	aux = c1->store->first;
	while (aux != c1)
	{
		if (aux == c2)
			break;
		aux = aux->next;
	}
	pthread_mutex_unlock(&c2->store->scheduler);
	return (aux == c1);
}

void	*ft_calloc(size_t n)
{
	void	*p;

	p = malloc(n);
	if (!p)
		return (NULL);
	memset(p, 0, n);
	return (p);
}