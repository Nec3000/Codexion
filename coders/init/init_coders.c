#include "../codex.h"

int	init_coders(t_info	*info)
{
	int	i;

	i = 0;
	while (i < info->number_of_coders)
	{
		info->coders[i].id = i + 1;
		info->coders[i].info = info;
	}
}