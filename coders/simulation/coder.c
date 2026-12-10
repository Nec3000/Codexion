/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:22:08 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 22:36:34 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static void	update_finished(t_coder *coder)
{
	coder->n_compiles++;
	if (coder->n_compiles == coder->store->number_of_compiles_required)
	{
		pthread_mutex_lock(&coder->store->finish_info);
		coder->store->n_finished++;
		pthread_mutex_unlock(&coder->store->finish_info);
	}
}

static void	update_last_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->time_mutex);
	coder->last_compile_start = get_time_in_ms();
	pthread_mutex_unlock(&coder->time_mutex);
}

void	ft_usleep(long long ms, t_store *store)
{
	long long	start;

	start = get_time_in_ms();
	while (get_time_in_ms() - start < ms)
	{
		if (is_sim_finished(store))
			break ;
		usleep(500);
	}
}

static void	action(t_coder *coder, int action)
{
	if (is_sim_finished(coder->store))
		return ;
	if (action == COMPILE)
	{
		update_last_compile(coder);
		print_log(coder, COMPILE_LOG, 1);
		ft_usleep(coder->store->time_to_compile, coder->store);
		drop_donglers(coder);
		update_finished(coder);
	}
	if (action == DEBUG)
	{
		print_log(coder, DEBUG_LOG, 0);
		ft_usleep(coder->store->time_to_debug, coder->store);
	}
	if (action == REFACTOR)
	{
		print_log(coder, REFACTOR_LOG, 0);
		ft_usleep(coder->store->time_to_refactor, coder->store);
	}
}

void	*coding_loop(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *) arg;
	while (!is_sim_finished(coder->store))
	{
		manage_queue(coder);
		action(coder, COMPILE);
		action(coder, DEBUG);
		action(coder, REFACTOR);
	}
	return (NULL);
}
