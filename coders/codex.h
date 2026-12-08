#ifndef CODEX_H
# define CODEX_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/time.h>

# define MAX_CODERS 200

# define FIFO 1
# define EDF 2

# define COMPILE 1
# define DEBUG 2
# define REFACTOR 3

# define COMPILE_LOG "%lld %hhu is compiling"
# define DEBUG_LOG "%lld %hhu is debugging"
# define REFACTOR_LOG "%lld %hhu is refactoring"
# define DONGLE_LOG "%lld %hhu has taken a dongle"
# define BURNOUT_LOG "%lld %hhu has burned out"

# define EC_INCORRECT_AMOUNT_ARGS 1
# define EC_MEM_RES_ERR 2
# define EC_PARSE 3
# define EC_TOO_MANY_CODERS 4
# define EC_INVALID_SCHEDULER 5

typedef struct s_dongler
{
	long long		cooldown;
	pthread_mutex_t	lock;
}	t_dongler;
//Note: max id is 200, so a u-char is enough
typedef struct s_coder
{
	unsigned char	id;
	int				n_compiles;
	long long		last_compile_start;
	pthread_t		pth_id;
	pthread_mutex_t	time_mutex;
	t_store			*store;
	t_coder			*next;
}   t_coder;

typedef struct s_store
{
	t_coder         *coders;
	t_coder			*first;
	t_dongler		*donglers;
	pthread_cond_t	queue;
	pthread_mutex_t	printer;
	pthread_mutex_t	finish_info;
	pthread_mutex_t	scheduler;
	unsigned char	n_finished;
	unsigned char	scheduler_type;
	unsigned char	is_finished;
	long long		start_time;
	int     		number_of_coders;
	int     		time_to_burnout;
	int     		time_to_compile;
	int     		time_to_debug;
	int     		time_to_refactor;
	int     		number_of_compiles_required;
	int     		dongle_cooldown;
}   t_store;

int	priority(t_coder *c1, t_coder *c2);
void		print_log(t_coder *coder, char *msg);
int			is_sim_finished(t_store *store);
long long	get_time_in_ms(void);
void		free_store(t_store *store);
int			check_args(char **av, t_store *store);
void		*ft_calloc(size_t n);
int			print_parse_err();
int			print_max_coders_err(int n);
int			print_scheduler_err(char *s);
#endif