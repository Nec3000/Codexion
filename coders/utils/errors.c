#include "../codex.h"

int	print_parse_err()
{
	printf("ERROR. Incorrect amount of arguments. Usage: "
			"number_of_coders time_to_burnout time_to_compile time_to_debug "
			"time_to_refactor number_of_compiles_required "
			"dongle_cooldown scheduler");
	return (EC_INCORRECT_AMOUNT_ARGS);
}

int	print_max_coders_err(int n)
{
	printf("ERROR. Too many coders, got %d, max is 200", n);
	return (EC_TOO_MANY_CODERS);
}

int	print_scheduler_err(char *s)
{
	printf("ERROR. Invalid scheduler, got '%s', valid: 'fifo' or 'edf'", s);
	return (EC_INVALID_SCHEDULER);
}