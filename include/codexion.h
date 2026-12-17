/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 11:56:12 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 14:12:20 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_config
{
	int					nb_coders;
	long				time_to_burnout;
	long				time_to_compile;
	long				time_to_debug;
	long				time_to_refactor;
	int					nb_compiles_required;
	long				dongle_cooldown;
	int					use_edf;
}						t_config;

typedef struct s_data	t_data;

typedef struct s_node
{
	long				key;
	int					id;
}						t_node;

typedef struct s_heap
{
	t_node				*nodes;
	int					size;
	int					cap;
}						t_heap;

typedef struct s_dongle
{
	int					taken;
	long				ticket;
	long				available_at;
	t_heap				queue;
}						t_dongle;

typedef struct s_coder
{
	int					id;
	pthread_t			thread;
	t_dongle			*left;
	t_dongle			*right;
	int					compiling;
	int					first;
	long				last_compile_start;
	long				start_offset;
	long				next_start;
	int					nb_compiles;
	t_data				*data;
}						t_coder;

struct					s_data
{
	t_config			cfg;
	long				start_times;
	int					stop;
	int					started;
	int					entered;
	t_coder				*coders;
	t_dongle			*dongles;
	pthread_mutex_t		log_mutex;
	pthread_mutex_t		state_mutex;
	pthread_mutex_t		sched_mutex;
	pthread_cond_t		sched_cond;
	pthread_t			monitor;
};
int						parse_args(int argc, char **argv, t_config *cfg);
int						parse_num(char *s);
long					current_time_ms(void);
void					wait_ms(t_data *data, long ms);
void					cleanup(t_data *data);
int						init_data(t_data *data, t_config *cfg);
void					log_state(t_coder *coder, char *msg);
void					log_burnout(t_coder *coder);
void					*coder_routine(void *arg);
int						start_simulation(t_data *data);
void					destroy_dongles(t_data *data, int count);
void					destroy_sched(t_data *data);
void					destroy_mutexes(t_data *data);
int						is_stopped(t_data *data);
void					wake_all_dongles(t_data *data);
void					set_stop(t_data *data);
void					*monitor_routine(void *arg);
int						node_less(t_node *a, t_node *b);
void					heap_swap(t_node *a, t_node *b);
void					shift_up(t_heap *heap, int i);
void					shift_down(t_heap *heap, int i);
int						heap_init(t_heap *heap, int cap);
void					heap_destroy(t_heap *heap);
int						heap_push(t_heap *heap, long key, int id);
int						heap_top_id(t_heap *heap);
void					heap_remove(t_heap *heap, int id);
int						init_sched(t_data *data);
int						enqueue(t_coder *coder);
long					ready_at(t_coder *coder);
int						take_both(t_coder *coder);
void					release_both(t_coder *coder, long cooldown);
int						quiet_zone(t_coder *coder);
void					log_taken(t_coder *coder);
int						print_usage(char *prog);
char					*id_args(int i);
int						coder_rank(t_coder *coder);
long					get_key(t_coder *coder, long ticket);
void					barrier_wait(t_coder *coder);
#endif
