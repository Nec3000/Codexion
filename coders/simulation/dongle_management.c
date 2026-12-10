/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:22:53 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:40:44 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static void	drop_dongler(t_dongler *dongler, long long curr)
{
	pthread_mutex_lock(&dongler->lock);
	dongler->is_active = 0;
	if (curr)
		dongler->cooldown = curr;
	pthread_mutex_unlock(&dongler->lock);
}

void	drop_donglers(t_coder *coder)
{
	t_dongler	*left;
	t_dongler	*right;
	long long	curr;
	t_store		*store;

	store = coder->store;
	left = &store->donglers[coder->id - 1];
	right = &store->donglers[coder->id % store->number_of_coders];
	curr = get_time_in_ms();
	drop_dongler(left, curr);
	drop_dongler(right, curr);
	pthread_mutex_lock(&store->scheduler);
	pthread_cond_broadcast(&store->queue);
	pthread_mutex_unlock(&store->scheduler);
}

static int	try_dongle(t_dongler *dongler, t_store *store)
{
	int	res;

	pthread_mutex_lock(&dongler->lock);
	res = (!dongler->is_active
			&& get_time_in_ms() - dongler->cooldown >= store->dongle_cooldown);
	if (res)
		dongler->is_active = 1;
	pthread_mutex_unlock(&dongler->lock);
	return (res);
}

int	take_dongles(t_coder *coder)
{
	t_dongler		*ds;
	unsigned char	n;

	n = coder->store->number_of_coders;
	ds = coder->store->donglers;
	if (try_dongle(&ds[(coder->id - 1)], coder->store))
	{
		if (n != 1 && try_dongle(&ds[(coder->id) % n], coder->store))
		{
			print_log(coder, DONGLE_LOG);
			print_log(coder, DONGLE_LOG);
			return (1);
		}
		drop_dongler(&ds[coder->id - 1], 0);
	}
	return (0);
}
