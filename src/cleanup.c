/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:42:41 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:42:42 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

void	destroy_dongles(t_data *data, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		heap_destroy(&data->dongles[i].queue);
		i++;
	}
}

void	destroy_sched(t_data *data)
{
	pthread_mutex_destroy(&data->sched_mutex);
	pthread_cond_destroy(&data->sched_cond);
}

void	destroy_mutexes(t_data *data)
{
	pthread_mutex_destroy(&data->log_mutex);
	pthread_mutex_destroy(&data->state_mutex);
}

void	cleanup(t_data *data)
{
	if (data->dongles)
	{
		destroy_dongles(data, data->cfg.nb_coders);
		free(data->dongles);
	}
	free(data->coders);
	destroy_sched(data);
	destroy_mutexes(data);
}
