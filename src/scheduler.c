/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:42 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:44:43 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int	init_sched(t_data *data)
{
	if (pthread_mutex_init(&data->sched_mutex, NULL))
		return (1);
	if (pthread_cond_init(&data->sched_cond, NULL))
	{
		pthread_mutex_destroy(&data->sched_mutex);
		return (1);
	}
	return (0);
}

static int	push_one(t_coder *coder, t_dongle *dongle)
{
	long	ticket;

	ticket = dongle->ticket;
	dongle->ticket++;
	return (heap_push(&dongle->queue, get_key(coder, ticket), coder->id));
}

int	enqueue(t_coder *coder)
{
	if (push_one(coder, coder->left) != 0)
		return (1);
	if (push_one(coder, coder->right) != 0)
		return (1);
	if (!coder->first)
		coder->data->entered++;
	return (0);
}

void	barrier_wait(t_coder *coder)
{
	t_data	*data;

	data = coder->data;
	while (!is_stopped(data) && !coder->first
		&& data->entered < data->cfg.nb_coders)
		pthread_cond_wait(&data->sched_cond, &data->sched_mutex);
}

long	ready_at(t_coder *coder)
{
	t_dongle	*left;
	t_dongle	*right;

	left = coder->left;
	right = coder->right;
	if (left->taken || right->taken || quiet_zone(coder))
		return (-1);
	if (heap_top_id(&left->queue) != coder->id && left->queue.size > 0)
		return (-1);
	if (heap_top_id(&right->queue) != coder->id && right->queue.size > 0)
		return (-1);
	if (left->available_at > right->available_at)
		return (left->available_at);
	return (right->available_at);
}
