/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:38:56 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:39:58 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

int	fill_store(t_store *store, int *parsed)
{
	store->coders = ft_calloc(parsed[0] * sizeof(t_coder));
	store->donglers = ft_calloc(parsed[0] * sizeof(t_dongler));
	if (!store->donglers || !store->coders)
		return (free_store(store), EC_MEM_RES);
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

int	parse(char *arg, int checked)
{
	long	x;
	char	*start;

	start = arg;
	x = 0;
	while (*arg)
	{
		if (*arg < '0' || *arg > '9')
			return (parse_error(start, EM_NOT_NUMBER, checked, EC_NOT_NUMBER));
		x = x * 10 + (*arg - '0');
		if (x > INT_MAX)
			return (parse_error(start, EM_INT_MAX, checked, EC_INT_MAX));
		arg++;
	}
	if (checked == 1 && x > MAX_CODERS)
		return (parse_error(start, EM_MAX_CODERS, checked, EC_MAX_CODERS));
	if (checked != 7 && x == 0)
		return (
			parse_error(start, EM_VALUE_IS_ZERO, checked, EC_VALUE_IS_ZERO));
	return (x);
}

int	check_args(char **av, t_store *store)
{
	int	checked;
	int	parsed[7];

	checked = 1;
	while (checked < 8)
	{
		parsed[checked - 1] = parse(av[checked], checked);
		if (parsed[checked - 1] < 0)
			return (parsed[checked - 1] * -1);
		checked++;
	}
	if (!strcmp(av[checked], "fifo"))
		store->scheduler_type = FIFO;
	else if (!strcmp(av[checked], "edf"))
		store->scheduler_type = EDF;
	else
		return (scheduler_err(av[checked]));
	return (fill_store(store, parsed));
}
