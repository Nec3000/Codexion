#include "../codex.h"

int	fill_store(t_store *store, int *parsed)
{
	store->coders = ft_calloc(parsed[0] * sizeof(t_coder));
	store->donglers = ft_calloc(parsed[0] * sizeof(t_dongler));
	if (!store->donglers || !store->coders)
		return (free_store(store), EC_MEM_RES_ERR);
	store->number_of_coders = parsed[0];
	store->time_to_burnout = parsed[1];
	store->time_to_compile = parsed[2];
	store->time_to_debug = parsed[3];
	store->time_to_refactor = parsed[4];
	store->number_of_compiles_required = parsed[5];
	store->dongle_cooldown = parsed[6];
	pthread_mutex_init(&store->printer, NULL);
	pthread_mutex_init(&store->scheduler, NULL);
	pthread_mutex_init(&store->finish_info, NULL);
	pthread_cond_init(&store->queue, NULL);
	store->start_time = get_time_in_ms();
	return (0);
}

int check_args(char **av, t_store *store)
{
    int checked;
    int	parsed[7];

    checked = 1;
    while(checked < 8)
    {
        parsed[checked - 1] = atoi(av[checked]);
		if (checked == 1 && parsed[0] >= MAX_CODERS)
			return (print_max_coders_err(parsed[0]));
        if (parsed[checked - 1] <= 0)
            return (print_parse_err(av, checked), 0);
        checked++;
    }
	if (!strcmp(av[checked], "fifo"))
		store->scheduler_type = FIFO;
	else if (!strcmp(av[checked], "edf"))
		store->scheduler_type = EDF;
	else
		return (print_scheduler_err(av[checked]));
	return (fill_store(store, parsed));
}
