/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 16:14:46 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 16:11:19 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*routine(void *args)
{
	t_philo	*p;

	p = (t_philo *)args;
	if (p->data->args.philos_num > 1 && p->id % 2 == 0)
		usleep((p->data->args.time2eat / 2) * 1000);
	while (1)
	{
		pthread_mutex_lock(&p->data->locked);
		if (!p->data->alive)
		{
			pthread_mutex_unlock(&p->data->locked);
			break ;
		}
		pthread_mutex_unlock(&p->data->locked);
		thinking(p);
		usleep(p->data->args.time2eat * 1000);
		if (tea_time(p))
			break ;
		sleeping(p);
		usleep(1000);
	}
	return (NULL);
}

static int	monitor_meals_checker(t_shared_data *data, int *i)
{
	pthread_mutex_lock(&data->locked);
	(*i) = -1;
	while (++(*i) < data->args.philos_num)
	{
		if (data->philos[(*i)].ate_times < data->args.have2eat)
		{
			pthread_mutex_unlock(&data->locked);
			return (1);
		}
	}
	pthread_mutex_unlock(&data->locked);
	return (0);
}

static void	*sim_check(t_shared_data **data)
{
	pthread_mutex_lock(&(*data)->locked);
	(*data)->alive = 0;
	pthread_mutex_unlock(&(*data)->locked);
	return (NULL);
}

void	*monitor_thread(void *args)
{
	t_shared_data	*data;
	int				i;

	data = (t_shared_data *)args;
	while (1)
	{
		i = -1;
		while (++i < data->args.philos_num)
		{
			if (died(&data->philos[i]))
				return (NULL);
		}
		if (data->args.have2eat > 0)
		{
			if (monitor_meals_checker(data, &i))
			{
				usleep(1000);
				continue ;
			}
			if (i == data->args.philos_num)
				return (sim_check(&data));
		}
		usleep(data->args.time2eat * 1000);
	}
	return (NULL);
}
