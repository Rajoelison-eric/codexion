/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:59 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:45:00 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	sleep_ms(t_data *data, long ms)
{
	long	end;

	end = get_time_ms() + ms;
	while (get_time_ms() < end && !is_stopped(data))
	{
		usleep(500);
	}
}
