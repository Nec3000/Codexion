#include "../codex.h"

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