#include "../codex.h"

void    launch_threads(t_info *info)
{
    int i;

    i = 0;
    while (i < info->number_of_coders)
	{
        pthread_create(&info->coders[i].pth_id, NULL, NULL, &info->coders[i]);
		i++;
	}
}

void	join_threads(t_info *info)
{
	int	i;

	i = 0;
	while (i < info->number_of_coders)
		pthread_join(info->coders[i++].pth_id, NULL);
}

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