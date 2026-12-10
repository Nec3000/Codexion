/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:22:00 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:37:23 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

void	free_store(t_store *store)
{
	if (store->coders)
		free(store->coders);
	if (store->donglers)
		free(store->donglers);
	free(store);
}

long long	get_time_passed(t_store *store)
{
	return (get_time_in_ms() - store->start_time);
}

long long	get_time_in_ms(void)
{
	struct timeval	t;

	gettimeofday(&t, NULL);
	return (t.tv_sec * 1000LL + t.tv_usec / 1000);
}

int	is_sim_finished(t_store *store)
{
	int	res;

	pthread_mutex_lock(&store->finish_info);
	res = store->is_finished;
	pthread_mutex_unlock(&store->finish_info);
	return (res);
}

void	*ft_calloc(size_t n)
{
	void	*p;

	p = malloc(n);
	if (!p)
		return (NULL);
	memset(p, 0, n);
	return (p);
}
