/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 18:01:30 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 11:57:18 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	get_args(char **args, t_shared_data *data)
{
	data->args.philos_num = ft_atoi(args[1]);
	data->args.time2die = ft_atoi(args[2]);
	data->args.time2eat = ft_atoi(args[3]);
	data->args.time2sleep = ft_atoi(args[4]);
	if (args[5])
		data->args.have2eat = ft_atoi(args[5]);
	else
		data->args.have2eat = -1;
}

int	get_forks(t_shared_data *data, int *num_of_forks)
{
	int			i;

	*num_of_forks = 0;
	data->forks = malloc(sizeof(pthread_mutex_t) * (data->args.philos_num));
	if (!data->forks)
		return (0);
	i = -1;
	while (++i < data->args.philos_num)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
			return (0);
		(*num_of_forks)++;
	}
	return (1);
}

void	philo_helper_init(t_shared_data *data, int i, int k)
{
	data->philos[i].last_meal = data->starting_time;
	data->philos[i].id = i + 1;
	data->philos[i].ate_times = 0;
	data->philos[i].forks.left = i;
	data->philos[i].forks.right = k;
	data->philos[i].data = data;
}

int	init_philos(t_shared_data *data)
{
	int	left;
	int	right;

	data->philos = malloc(sizeof(t_philo) * data->args.philos_num);
	if (!data->philos)
		return (0);
	left = 0;
	while (left < data->args.philos_num)
	{
		right = (left + 1) % data->args.philos_num;
		philo_helper_init(data, left, right);
		left++;
	}
	return (1);
}
