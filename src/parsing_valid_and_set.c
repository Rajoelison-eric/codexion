/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_valid_and_set.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:18 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/17 13:10:03 by erirajoe         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	print_usage(char *prog)
{
	fprintf(stderr, "Usage: %s coders burnout compile debug refactor "
		"compiles_required cooldown fifo|edf\n",
		prog);
	return (1);
}

char	*id_args(int j)
{
	if (j == 0)
		return ("Number_of_coder");
	if (j == 1)
		return ("time_to_burnout");
	if (j == 2)
		return ("time_to_compile");
	if (j == 3)
		return ("time_to_debug");
	if (j == 4)
		return ("time_to_refactor");
	if (j == 5)
		return ("number_of_compilation");
	return ("cooldown");
}

int	parse_num(char *valu)
{
	long	nbr;
	int		i;

	i = 0;
	if (!valu || valu[0] == '\0')
		return (0);
	if (valu[i] == '+')
		i++;
	if (valu[i] == '\0')
		return (0);
	nbr = 0;
	while (valu[i])
	{
		if (valu[i] < '0' || valu[i] > '9')
			return (0);
		nbr = nbr * 10 + (valu[i] - '0');
		if (nbr > INT_MAX)
			return (0);
		i++;
	}
	return (1);
}
