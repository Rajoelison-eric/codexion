/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:43:02 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 13:59:31 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wait_until(t_data *data, long when)
{
	(void)when;
	pthread_mutex_unlock(&data->sched_mutex);
	usleep(500);
	pthread_mutex_lock(&data->sched_mutex);
}

static void	wait_turn(t_coder *coder)
{
	t_data	*data;
	long	when;

	data = coder->data;
	while (!is_stopped(data))
	{
		when = ready_at(coder);
		if (when < 0)
			pthread_cond_wait(&data->sched_cond, &data->sched_mutex);
		else if (when > current_time_ms())
			wait_until(data, when);
		else
			return ;
	}
}

static void	grab(t_coder *coder)
{
	heap_remove(&coder->left->queue, coder->id);
	heap_remove(&coder->right->queue, coder->id);
	coder->left->taken = 1;
	coder->right->taken = 1;
	coder->compiling = 1;
	if (!coder->first)
		coder->data->started++;
	coder->first = 1;
	pthread_cond_broadcast(&coder->data->sched_cond);
}

int	take_both(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	pthread_mutex_lock(&data->sched_mutex);
	if (is_stopped(data) || enqueue(coder))
	{
		pthread_mutex_unlock(&data->sched_mutex);
		return (1);
	}
	pthread_cond_broadcast(&data->sched_cond);
	barrier_wait(coder);
	wait_turn(coder);
	if (is_stopped(data))
	{
		pthread_mutex_unlock(&data->sched_mutex);
		return (1);
	}
	grab(coder);
	pthread_mutex_unlock(&data->sched_mutex);
	log_taken(coder);
	return (0);
}

void	release_both(t_coder *coder, long cooldown)
{
	t_data	*data;
	long	free_at;

	data = coder->data;
	free_at = current_time_ms() + cooldown;
	pthread_mutex_lock(&data->sched_mutex);
	coder->left->taken = 0;
	coder->left->available_at = free_at;
	coder->right->taken = 0;
	coder->right->available_at = free_at;
	coder->compiling = 0;
	pthread_cond_broadcast(&data->sched_cond);
	pthread_mutex_unlock(&data->sched_mutex);
}
