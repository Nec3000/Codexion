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

void	*ft_calloc(size_t n)
{
	void	*p;

	p = malloc(n);
	if (!p)
		return (NULL);
	memset(p, 0, n);
	return (p);
}