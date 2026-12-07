#include "../codex.h"

int	init_donglers(t_store *store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
		pthread_mutex_init(&store->donglers[i++].lock, NULL);
}