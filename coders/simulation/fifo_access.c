/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fifo_access.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:23:01 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:41:31 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

void	add_to_fifo(t_coder *coder)
{
	t_coder	*aux;

	aux = coder->store->first;
	if (!aux)
		coder->store->first = coder;
	else
	{
		while (aux->next)
			aux = aux->next;
		aux->next = coder;
	}
}
