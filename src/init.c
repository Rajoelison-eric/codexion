/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:43:38 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 13:09:53 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_one_dongle(t_dongle *dongle)
{
	dongle->taken = 0;
	dongle->available_at = 0;
	dongle->ticket = 0;
	return (heap_init(&dongle->queue, 2));
}

static int	init_dongles(t_data *data)
{
	int	i;
	int	n;

	n = data->cfg.nb_coders;
	data->dongles = malloc(sizeof(t_dongle) * n);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < n)
	{
		if (init_one_dongle(&data->dongles[i]))
		{
			destroy_dongles(data, i);
			free(data->dongles);
			data->dongles = NULL;
			return (1);
		}
		i++;
	}
	return (0);
}

static int	init_coders(t_data *data)
{
	int	i;
	int	n;

	n = data->cfg.nb_coders;
	data->coders = malloc(sizeof(t_coder) * n);
	if (!data->coders)
		return (1);
	i = 0;
	while (i < n)
	{
		data->coders[i].id = i + 1;
		data->coders[i].left = &data->dongles[(i + n - 1) % n];
		data->coders[i].right = &data->dongles[i];
		data->coders[i].last_compile_start = data->start_times;
		data->coders[i].compiling = 0;
		data->coders[i].first = 0;
		data->coders[i].nb_compiles = 0;
		data->coders[i].data = data;
		i++;
	}
	return (0);
}

static int	init_mutexes(t_data *data)
{
	if (pthread_mutex_init(&data->log_mutex, NULL))
		return (1);
	if (pthread_mutex_init(&data->state_mutex, NULL))
	{
		pthread_mutex_destroy(&data->log_mutex);
		return (1);
	}
	return (0);
}

int	init_data(t_data *data, t_config *cfg)
{
	memset(data, 0, sizeof(t_data));
	data->cfg = *cfg;
	if (init_mutexes(data))
		return (1);
	if (init_sched(data))
	{
		destroy_mutexes(data);
		return (1);
	}
	if (init_dongles(data) || init_coders(data))
	{
		cleanup(data);
		return (1);
	}
	return (0);
}
