#include "../codex.h"

int	init_donglers(t_info *info)
{
	int	i;

	i = 0;
	while (i < info->number_of_coders)
		pthread_mutex_init(&info->donglers[i++].lock, NULL);
}