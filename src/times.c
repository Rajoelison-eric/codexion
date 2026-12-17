/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   times.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:59 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 14:11:13 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	current_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	wait_ms(t_data *data, long ms)
{
	long	end;

	end = current_time_ms() + ms;
	while (current_time_ms() < end && !is_stopped(data))
	{
		usleep(500);
	}
}
