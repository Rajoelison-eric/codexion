/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   priority.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:35 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:44:36 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int	coder_rank(t_coder *coder)
{
	int	n;

	n = coder->data->cfg.nb_coders;
	if (n % 2 == 1 && n > 1 && coder->id == n)
		return (2);
	if (coder->id % 2 == 1)
		return (0);
	return (1);
}

long	get_key(t_coder *coder, long ticket)
{
	long	key;
	int		n;

	n = coder->data->cfg.nb_coders;
	if (!coder->first && n >= 4)
		return ((coder_rank(coder) - 4) * (n + 1) + (n + 1 - coder->id));
	if (!coder->first)
		return (coder->id - n - 1);
	key = ticket;
	if (coder->data->cfg.use_edf)
	{
		pthread_mutex_lock(&coder->data->state_mutex);
		key = coder->last_compile_start + coder->data->cfg.time_to_burnout;
		pthread_mutex_unlock(&coder->data->state_mutex);
	}
	return (key);
}

static int	blocks(t_coder *me, t_coder *other)
{
	if (other->compiling)
		return (1);
	if (coder_rank(other) == coder_rank(me) && other->id > me->id
		&& !other->first)
		return (1);
	return (0);
}

static int	tight(t_data *data)
{
	long	phases;

	phases = 2;
	if (data->cfg.nb_coders % 2 == 1)
		phases = 3;
	return (phases * (data->cfg.time_to_compile
			+ data->cfg.dongle_cooldown) >= data->cfg.time_to_burnout);
}

int	quiet_zone(t_coder *coder)
{
	t_coder	*all;
	int		n;
	int		i;

	all = coder->data->coders;
	n = coder->data->cfg.nb_coders;
	i = coder->id - 1;
	if (n < 4 || coder->data->started >= n || !tight(coder->data))
		return (0);
	if (blocks(coder, &all[(i + 2) % n]))
		return (1);
	if (blocks(coder, &all[(i + n - 2) % n]))
		return (1);
	return (0);
}
