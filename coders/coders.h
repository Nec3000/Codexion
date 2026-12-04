#ifndef CODERS_H
# define CODERS_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>

# define MAX_CODERS 200
# define EC_INCORRECT_AMOUNT_ARGS 1
# define EC_MEM_RES_ERR 2
# define EC_PARSE 3
# define EC_TOO_MANY_CODERS 4
# define EC_INVALID_SCHEDULER 5


typedef struct s_info
{
    int     number_of_coders;
    int     time_to_burnout;
    int     time_to_compile;
    int     time_to_debug;
    int     time_to_refactor;
    int     number_of_compiles_required;
    int     dongle_cooldown;
    char    *scheduler;
}   t_info;

int		check_args(char **av, t_info *info);
void	*ft_calloc(size_t n);
int		print_parse_err();
int		print_max_coders_err(int n);
int		print_scheduler_err(char *s);
#endif