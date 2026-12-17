/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:27 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 14:33:24 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	set_scheduler(char *s, t_config *cfg)
{
	if (strcmp(s, "fifo") == 0)
		cfg->use_edf = 0;
	else if (strcmp(s, "lifo") == 0)
		cfg->use_edf = 2;
	else if (strcmp(s, "edf") == 0)
		cfg->use_edf = 1;
	else
		return (1);
	return (0);
}

static void	fill_config(long *valu, t_config *cfg)
{
	cfg->nb_coders = (int)valu[0];
	cfg->time_to_burnout = valu[1];
	cfg->time_to_compile = valu[2];
	cfg->time_to_debug = valu[3];
	cfg->time_to_refactor = valu[4];
	cfg->nb_compiles_required = (int)valu[5];
	cfg->dongle_cooldown = valu[6];
}

static int	raise_error(char *msg)
{
	fprintf(stderr, "Error: %s\n", msg);
	return (1);
}

int	parse_args(int argc, char **argv, t_config *cfg)
{
	long	v[7];
	int		i;

	if (argc != 9)
		return (print_usage(argv[0]));
	i = 0;
	while (i < 7)
	{
		if (!parse_num(argv[i + 1]))
			return (fprintf(stderr, "%s: LONG MAX, negative values, "
					"letters and empty strings are not accepted,",
					id_args(i)));
		v[i] = atoi(argv[i + 1]);
		i++;
	}
	if (v[0] < 1 || v[1] < 1 || v[2] < 1)
		return (raise_error("coders, "
				"time_to_burnout and time _to_compile "
				"must be greater than 0."));
	if (set_scheduler(argv[8], cfg))
		return (raise_error("must be 'fifo' or 'edf'"));
	if (v[5] < 1)
		return (raise_error("Required compilations must be greater than 0."));
	fill_config(v, cfg);
	return (0);
}
