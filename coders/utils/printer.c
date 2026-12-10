/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:21:55 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 22:45:19 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

void	print_log(t_coder *coder, char *msg, int is_compile)
{
	long long	t;

	pthread_mutex_lock(&coder->store->printer);
	t = get_time_passed(coder->store);
	if (!is_sim_finished(coder->store))
	{
		if (is_compile)
		{
			printf(DONGLE_LOG, t, coder->id);
			printf(DONGLE_LOG, t, coder->id);
		}
		printf(msg, t, coder->id);
	}
	pthread_mutex_unlock(&coder->store->printer);
}
