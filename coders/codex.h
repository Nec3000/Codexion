/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: niesteba <niesteba@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 12:23:58 by niesteba          #+#    #+#             */
/*   Updated: 2026/12/10 22:46:44 by niesteba         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEX_H
# define CODEX_H

# include <stdlib.h>
# include <stdio.h>
# include <string.h>
# include <unistd.h>
# include <pthread.h>
# include <limits.h>
# include <sys/time.h>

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
# define BURNOUT_LOG "%lld %hhu burned out\n"

# define EM_NOT_NUMBER "ERROR. Parameter %d: got %s, not numeric"
# define EM_INT_MAX "ERROR. Parameter %d: got %s, value too high"
# define EM_MAX_CODERS "ERROR. Parameter %d: number of coders is %s, max is 200"
# define EM_VALUE_IS_ZERO "ERROR. Paramter %d: got %s, only cooldown can be 0"

# define EC_INCORRECT_AMOUNT_ARGS 1
# define EC_MEM_RES 2
# define EC_NOT_NUMBER 3
# define EC_INT_MAX 4
# define EC_MAX_CODERS 5
# define EC_VALUE_IS_ZERO 6
# define EC_INVALID_SCHEDULER 7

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
}	t_coder;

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
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
}	t_store;

int			priority(t_coder *c1, t_coder *c2);
int			is_dongle_free(t_dongler *d, t_store *store);
int			can_compile(t_coder *c);
int			amount_err(void);
long long	get_time_passed(t_store *store);
void		launch_threads(t_store *store);
void		*monitoring(void *arg);
void		*coding_loop(void *arg);
void		add_to_fifo(t_coder *coder);
void		add_to_priority_queue(t_coder *coder);
void		drop_donglers(t_coder *coder);
int			take_dongles(t_coder *coder);
void		manage_queue(t_coder *coder);
void		print_log(t_coder *coder, char *msg, int is_compile);
int			is_sim_finished(t_store *store);
long long	get_time_in_ms(void);
void		free_store(t_store *store);
int			check_args(char **av, t_store *store);
void		*ft_calloc(size_t n);
int			parse_error(char *arg, char *msg, int checked, int err_code);
int			scheduler_err(char *s);
#endif
