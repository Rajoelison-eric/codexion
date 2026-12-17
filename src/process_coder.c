/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_coder.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:42:54 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 14:13:09 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	wait_stop(t_coder *coder)
{
	while (!is_stopped(coder->data))
		usleep(500);
	return (1);
}

static int	take_forks(t_coder *coder)
{
	if (coder->left == coder->right)
	{
		log_state(coder, "has taken a dongle");
		return (wait_stop(coder));
	}
	else
		return (take_both(coder));
}

static void	start_compile(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	pthread_mutex_lock(&data->state_mutex);
	coder->last_compile_start = current_time_ms();
	pthread_mutex_unlock(&data->state_mutex);
	log_state(coder, "is compiling");
}

static void	end_cycle(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	release_both(coder, data->cfg.dongle_cooldown);
	log_state(coder, "is debugging");
	wait_ms(data, data->cfg.time_to_debug);
	log_state(coder, "is refactoring");
	wait_ms(data, data->cfg.time_to_refactor);
	pthread_mutex_lock(&data->state_mutex);
	coder->nb_compiles++;
	pthread_mutex_unlock(&data->state_mutex);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;
	t_data	*data;

	coder = (t_coder *)arg;
	data = coder->data;
	while (coder->nb_compiles < data->cfg.nb_compiles_required
		&& !is_stopped(data))
	{
		if (take_forks(coder))
			return (NULL);
		start_compile(coder);
		wait_ms(data, data->cfg.time_to_compile);
		end_cycle(coder);
	}
	return (NULL);
}
