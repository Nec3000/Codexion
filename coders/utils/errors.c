#include "../codex.h"

int	amount_err()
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