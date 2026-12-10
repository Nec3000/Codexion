/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_threads.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:37:31 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 18:40:10 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static void	init_coders(t_store	*store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
	{
		store->coders[i].id = i + 1;
		store->coders[i].store = store;
		store->coders[i].last_compile_start = store->start_time;
		pthread_mutex_init(&store->coders[i].time_mutex, NULL);
		i++;
	}
}

static void	init_donglers(t_store *store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
		pthread_mutex_init(&store->donglers[i++].lock, NULL);
}

static void	join_threads(t_store *store)
{
	int	i;

	i = 0;
	pthread_join(store->monitor, NULL);
	while (i < store->number_of_coders)
		pthread_join(store->coders[i++].pth_id, NULL);
}

void	destroy_all(t_store *store)
{
	int	i;

	i = 0;
	while (i < store->number_of_coders)
		pthread_mutex_destroy(&store->coders[i++].time_mutex);
	i = 0;
	while (i < store->number_of_coders)
		pthread_mutex_destroy(&store->donglers[i].lock);
	pthread_mutex_destroy(&store->printer);
	pthread_mutex_destroy(&store->scheduler);
	pthread_mutex_destroy(&store->finish_info);
	pthread_cond_destroy(&store->queue);
}

void	launch_threads(t_store *store)
{
	int	i;

	i = 0;
	init_coders(store);
	init_donglers(store);
	pthread_create(&store->monitor, NULL, monitoring, store);
	while (i < store->number_of_coders)
	{
		pthread_create(
			&store->coders[i].pth_id, NULL, coding_loop, &store->coders[i]);
		i++;
	}
	join_threads(store);
	
}
