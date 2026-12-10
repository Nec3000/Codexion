/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   queue_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 13:09:12 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 13:19:08 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

int	priority(t_coder *c1, t_coder *c2)
{
	t_coder	*aux;

	aux = c1->store->first;
	while (aux != c1)
	{
		if (aux == c2)
			break ;
		aux = aux->next;
	}
	return (aux == c1);
}

int	is_dongle_free(t_dongler *d, t_store *store)
{
	int	res;

	pthread_mutex_lock(&d->lock);
	res = !d->is_active
		&& get_time_in_ms() - d->cooldown >= store->dongle_cooldown;
	pthread_mutex_unlock(&d->lock);
	return (res);
}

int	can_compile(t_coder *c)
{
	t_dongler		*ds;
	unsigned char	n;

	n = c->store->number_of_coders;
	ds = c->store->donglers;
	return (is_dongle_free(&ds[c->id - 1], c->store)
		&& is_dongle_free(&ds[c->id % n], c->store));
}
