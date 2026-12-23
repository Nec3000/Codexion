/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_management.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:22:53 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 22:38:52 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static void	drop_dongle(t_dongle *dongle, long long curr)
{
	pthread_mutex_lock(&dongle->lock);
	dongle->is_active = 0;
	if (curr)
		dongle->cooldown = curr;
	pthread_mutex_unlock(&dongle->lock);
}

void	drop_dongles(t_coder *coder)
{
	t_dongle	*left;
	t_dongle	*right;
	long long	curr;
	t_store		*store;

	store = coder->store;
	left = &store->dongles[coder->id - 1];
	right = &store->dongles[coder->id % store->number_of_coders];
	curr = get_time_in_ms();
	drop_dongle(left, curr);
	drop_dongle(right, curr);
	pthread_mutex_lock(&store->scheduler);
	pthread_cond_broadcast(&store->queue);
	pthread_mutex_unlock(&store->scheduler);
}

static int	try_dongle(t_dongle *dongle, t_store *store)
{
	int	res;

	pthread_mutex_lock(&dongle->lock);
	res = (!dongle->is_active
			&& get_time_in_ms() - dongle->cooldown >= store->dongle_cooldown);
	if (res)
		dongle->is_active = 1;
	pthread_mutex_unlock(&dongle->lock);
	return (res);
}

int	take_dongles(t_coder *coder)
{
	t_dongle		*ds;
	unsigned char	n;

	n = coder->store->number_of_coders;
	ds = coder->store->dongles;
	if (try_dongle(&ds[(coder->id - 1)], coder->store))
	{
		if (n != 1 && try_dongle(&ds[(coder->id) % n], coder->store))
			return (1);
		drop_dongle(&ds[coder->id - 1], 0);
	}
	return (0);
}
