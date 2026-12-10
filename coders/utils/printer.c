/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printer.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:21:55 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:37:21 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

void	print_log(t_coder *coder, char *msg)
{
	pthread_mutex_lock(&coder->store->printer);
	if (!is_sim_finished(coder->store))
		printf(msg, get_time_passed(coder->store), coder->id);
	pthread_mutex_unlock(&coder->store->printer);
}
