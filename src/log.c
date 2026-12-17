/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:43:47 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 16:19:19 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_state(t_coder *coder, char *msg)
{
	t_data	*data;
	int		stopped;

	data = coder->data;
	pthread_mutex_lock(&data->log_mutex);
	pthread_mutex_lock(&data->state_mutex);
	stopped = data->stop;
	pthread_mutex_unlock(&data->state_mutex);
	if (!stopped)
		printf("%ld %d %s\n",
			current_time_ms() - data->start_times, coder->id, msg);
	pthread_mutex_unlock(&data->log_mutex);
}

void	log_taken(t_coder *coder)
{
	t_data	*data;
	int		stopped;

	data = coder->data;
	pthread_mutex_lock(&data->log_mutex);
	pthread_mutex_lock(&data->state_mutex);
	stopped = data->stop;
	pthread_mutex_unlock(&data->state_mutex);
	if (!stopped)
	{
		printf("%ld %d has taken a dongle\n",
			current_time_ms() - data->start_times,
			coder->id);
		printf("%ld %d has taken a dongle\n",
			current_time_ms() - data->start_times,
			coder->id);
	}
	pthread_mutex_unlock(&data->log_mutex);
}

void	log_burnout(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	pthread_mutex_lock(&data->log_mutex);
	if (!is_stopped(data))
		printf(
			"%ld %d burned out\n",
			current_time_ms() - data->start_times,
			coder->id);
	set_stop(data);
	pthread_mutex_unlock(&data->log_mutex);
}
