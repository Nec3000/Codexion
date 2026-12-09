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

# define COMPILE_LOG "%lld %hhu is compiling\n"
# define DEBUG_LOG "%lld %hhu is debugging\n"
# define REFACTOR_LOG "%lld %hhu is refactoring\n"
# define DONGLE_LOG "%lld %hhu has taken a dongle\n"
# define BURNOUT_LOG "%lld %hhu has burned out\n"

# define EC_INCORRECT_AMOUNT_ARGS 1
# define EC_MEM_RES_ERR 2
# define EC_PARSE 3
# define EC_TOO_MANY_CODERS 4
# define EC_INVALID_SCHEDULER 5

struct	s_coder;
struct	s_store;


typedef struct s_dongler
{
	unsigned char	is_active;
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
	struct s_store	*store;
	struct s_coder	*next;
}   t_coder;

typedef struct s_store
{
	struct s_coder	*coders;
	t_coder			*first;
	t_dongler		*donglers;
	pthread_cond_t	queue;
	pthread_mutex_t	printer;
	pthread_mutex_t	finish_info;
	pthread_mutex_t	scheduler;
	pthread_t		monitor;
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

long long	get_time_passed(t_store *store);
void    	launch_threads(t_store *store);
void		*monitoring(void *arg);
void		*coding_loop(void *arg);
void		add_to_fifo(t_coder *coder);
void		add_to_priority_queue(t_coder *coder);
void		drop_donglers(t_coder *coder);
int			take_dongles(t_coder *coder);
void		manage_queue(t_coder *coder);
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