/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:21:30 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:36:08 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codex.h"

int	main(int ac, char **av)
{
	t_store	*store;
	int		status;

	if (ac != 9)
		return (amount_err());
	store = ft_calloc(sizeof(t_store));
	if (!store)
		return (EC_MEM_RES);
	status = check_args(av, store);
	if (status)
		return (free(store), status);
	launch_threads(store);
	free_store(store);
}
