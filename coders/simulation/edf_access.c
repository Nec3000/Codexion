/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   edf_access.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:22:56 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:41:12 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

static int	check_place(t_coder *aux, t_coder *coder)
{
	int	res;

	pthread_mutex_lock(&coder->time_mutex);
	pthread_mutex_lock(&aux->time_mutex);
	res = aux->last_compile_start > coder->last_compile_start;
	pthread_mutex_unlock(&coder->time_mutex);
	pthread_mutex_unlock(&aux->time_mutex);
	return (res);
}

void	add_to_priority_queue(t_coder *coder)
{
	t_coder	*aux;

	aux = coder->store->first;
	if (!aux)
		coder->store->first = coder;
	else if (check_place(aux, coder))
	{
		coder->next = aux;
		coder->store->first = coder;
	}
	else
	{
		while (aux->next && !check_place(aux->next, coder))
			aux = aux->next;
		coder->next = aux->next;
		aux->next = coder;
	}
}
