#include "../codex.h"

void    launch_threads(t_store *store)
{
    int i;

    i = 0;
    while (i < store->number_of_coders)
	{
        pthread_create(&store->coders[i].pth_id, NULL, NULL, &store->coders[i]);
		i++;
	}
}

void	join_threads(t_store *store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
		pthread_join(store->coders[i++].pth_id, NULL);
}

int	init_coders(t_store	*store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
	{
		store->coders[i].id = i + 1;
		store->coders[i].store = store;
	}
}