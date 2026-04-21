/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/16 11:00:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 15:47:13 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_isdigit(int i)
{
	if (i >= '0' && i <= '9')
		return (1);
	return (0);
}

int	ft_atoi(const char *nptr)
{
	int			sign;
	long long	result;

	sign = 1;
	result = 0;
	while (*nptr == ' ' || (*nptr >= 9 && *nptr <= 13))
		nptr++;
	if (*nptr == '-' || *nptr == '+')
	{
		if (*nptr == '-')
			sign = -1;
		nptr++;
	}
	while (*nptr >= '0' && *nptr <= '9')
	{
		result = result * 10 + (*nptr - '0');
		if (result == 2147483647 && sign == 1)
			return (2147483647);
		if (result == 2147483648 && sign == -1)
			return (-2147483648);
		nptr++;
	}
	return ((int)(result * sign));
}

int	check_args(char **av, int ac)
{
	int		i;
	int		j;

	i = -1;
	while (++i < ac)
	{
		if (!av[i] || av[i][0] == '\0')
			return (0);
		j = -1;
		while (av[i][++j])
			if (!ft_isdigit(av[i][j]))
				return (0);
		if (ft_atoi(av[i]) <= 0)
			return (0);
	}
	return (1);
}

int	validate(char **av, int ac)
{
	if (ac != 4 && ac != 5)
		return (0);
	if (!check_args(av, ac))
		return (0);
	return (1);
}
