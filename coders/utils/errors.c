/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:21:40 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 12:37:13 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../codex.h"

int	amount_err(void)
{
	printf("ERROR. Incorrect amount of arguments. Usage: "
		"number_of_coders time_to_burnout time_to_compile time_to_debug "
		"time_to_refactor number_of_compiles_required "
		"dongle_cooldown scheduler");
	return (EC_INCORRECT_AMOUNT_ARGS);
}

int	parse_error(char *arg, char *msg, int checked, int err_code)
{
	printf(msg, checked, arg);
	return (err_code * -1);
}

int	scheduler_err(char *s)
{
	printf("ERROR. Invalid scheduler, got '%s', valid: 'fifo' or 'edf'", s);
	return (EC_INVALID_SCHEDULER);
}
