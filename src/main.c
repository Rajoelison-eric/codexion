/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:43:54 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:43:55 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

int	main(int argc, char **argv)
{
	t_config	cfg;
	t_data		data;
	int			ret;

	if (parse_args(argc, argv, &cfg) != 0)
		return (1);
	if (init_data(&data, &cfg))
		return (1);
	ret = start_simulation(&data);
	cleanup(&data);
	return (ret);
}
