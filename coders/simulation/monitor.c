/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:23:06 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:41:55 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static int	is_completed(t_store *store)
{
	int	is_completed;

	pthread_mutex_lock(&store->finish_info);
	is_completed = store->n_finished == store->number_of_coders;
	pthread_mutex_unlock(&store->finish_info);
	return (is_completed);
}

static int	check_burnout(t_store *store)
{
	long long	t;
	int			i;

	t = get_time_in_ms();
	i = 0;
	while (i < store->number_of_coders)
	{
		pthread_mutex_lock(&store->coders[i].time_mutex);
		if (t - store->coders[i].last_compile_start >= store->time_to_burnout)
		{
			pthread_mutex_unlock(&store->coders[i].time_mutex);
			return (i);
		}
		pthread_mutex_unlock(&store->coders[i].time_mutex);
		i++;
	}
	return (-1);
}

static void	end_sim(t_store *store, int b)
{
	pthread_mutex_lock(&store->printer);
	pthread_mutex_lock(&store->finish_info);
	if (b != -1)
		printf(BURNOUT_LOG, get_time_passed(store), store->coders[b].id);
	store->is_finished = 1;
	pthread_mutex_unlock(&store->finish_info);
	pthread_mutex_unlock(&store->printer);
	pthread_mutex_lock(&store->scheduler);
	pthread_cond_broadcast(&store->queue);
	pthread_mutex_unlock(&store->scheduler);
}

void	*monitoring(void *arg)
{
	t_store	*store;
	int		burned;

	store = (t_store *) arg;
	while (1)
	{
		burned = check_burnout(store);
		if (burned != -1 || is_completed(store))
			return (end_sim(store, burned), NULL);
		usleep(500);
	}
}
