/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:47 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 14:09:49 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	set_start_time(t_data *data)
{
	int	a;

	data->start_times = current_time_ms();
	a = 0;
	while (a < data->cfg.nb_coders)
	{
		data->coders[a].last_compile_start = data->start_times;
		a++;
	}
}

static int	create_thread(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->cfg.nb_coders)
	{
		if (pthread_create(&data->coders[i].thread, NULL, coder_routine,
				&data->coders[i]))
			return (i);
		i++;
	}
	return (i);
}

static void	join_threads(t_data *data, int count_created)
{
	int	i;

	i = 0;
	while (i < count_created)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
}

int	start_simulation(t_data *data)
{
	int	created;
	int	monitor_ok;

	set_start_time(data);
	created = create_thread(data);
	monitor_ok = 0;
	if (created == data->cfg.nb_coders)
		monitor_ok = !pthread_create(&data->monitor, NULL, monitor_routine,
				data);
	if (!monitor_ok)
		set_stop(data);
	join_threads(data, created);
	if (monitor_ok)
		pthread_join(data->monitor, NULL);
	return (created != data->cfg.nb_coders || !monitor_ok);
}
