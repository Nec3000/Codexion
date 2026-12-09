#include "../codex.h"

void	add_to_fifo(t_coder *coder)
{
	t_coder	*aux;

	aux = coder->store->first;
	if (!aux)
		coder->store->first = coder;
	else
	{
		while(aux->next)
			aux = aux->next;
		aux->next = coder;
	}
}
