#include "../codex.h"

int	fill_info(t_info *info, int *parsed)
{
	info->coders = malloc(parsed[0] * sizeof(t_coder));
	if (!info->coders)
		return (free_info(info), EC_MEM_RES_ERR);
	info->donglers = malloc(parsed[0] * sizeof(t_dongler));
	if (!info->donglers)
		return (free_info(info), EC_MEM_RES_ERR);
	info->number_of_coders = parsed[0];
	info->time_to_burnout = parsed[1];
	info->time_to_compile = parsed[2];
	info->time_to_debug = parsed[3];
	info->time_to_refactor = parsed[4];
	info->number_of_compiles_required = parsed[5];
	info->dongle_cooldown = parsed[6];
	return (0);
}

int check_args(char **av, t_info *info)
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
	if (strcmp(av[checked], "fifo") && strcmp(av[checked], "edf"))
		return (print_scheduler_err(av[checked]));
	info->scheduler = av[checked];
	return (fill_info(info, parsed));
}