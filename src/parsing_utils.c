/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: erirajoe <erirajoe@student.42antananari    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 15:44:18 by erirajoe          #+#    #+#             */
/*   Updated: 2026/12/14 15:44:19 by erirajoe         ###   ########.fr       */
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

char	*id_args(int i)
{
	if (i == 0)
		return ("Number_of_coder");
	if (i == 1)
		return ("time_to_burnout");
	if (i == 2)
		return ("time_to_compile");
	if (i == 3)
		return ("time_to_debug");
	if (i == 4)
		return ("time_to_refactor");
	if (i == 5)
		return ("number_of_compilation");
	return ("cooldown");
}

int	parse_num(char *s)
{
	long	n;
	int		i;

	i = 0;
	if (!s || s[0] == '\0')
		return (0);
	if (s[i] == '+')
		i++;
	if (s[i] == '\0')
		return (0);
	n = 0;
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		n = n * 10 + (s[i] - '0');
		if (n > INT_MAX)
			return (0);
		i++;
	}
	return (1);
}
