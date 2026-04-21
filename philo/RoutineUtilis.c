/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RoutineUtilis.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:09:13 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 16:03:20 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	one_philo(t_philo *p)
{
	pthread_mutex_lock(&p->data->forks[p->forks.left]);
	pthread_mutex_lock(&p->data->locked);
	if (p->data->alive)
		printf("%lld %d has taken a fork\n", micro_sec_time()
			- p->data->starting_time, p->id);
	pthread_mutex_unlock(&p->data->locked);
	usleep(p->data->args.time2die * 1000);
	pthread_mutex_unlock(&p->data->forks[p->forks.left]);
	return (1);
}

void	take_a_fork(t_philo *p)
{
	if (p->id % 2)
	{
		pthread_mutex_lock(&p->data->forks[p->forks.left]);
		has_taken_fork(p);
		pthread_mutex_lock(&p->data->forks[p->forks.right]);
		has_taken_fork(p);
		eating(p);
	}
	else
	{
		pthread_mutex_lock(&p->data->forks[p->forks.right]);
		has_taken_fork(p);
		pthread_mutex_lock(&p->data->forks[p->forks.left]);
		has_taken_fork(p);
		eating(p);
	}
}

void	unlock_forks(t_philo *p)
{
	if (p->id % 2)
	{
		pthread_mutex_unlock(&p->data->forks[p->forks.right]);
		pthread_mutex_unlock(&p->data->forks[p->forks.left]);
	}
	else
	{
		pthread_mutex_unlock(&p->data->forks[p->forks.left]);
		pthread_mutex_unlock(&p->data->forks[p->forks.right]);
	}
}

int	end_eating(t_philo *p)
{
	if (p->data->args.have2eat > 0)
		if (p->ate_times >= p->data->args.have2eat)
			return (1);
	return (0);
}

int	tea_time(t_philo *p)
{
	if (p->data->args.philos_num == 1)
		return (one_philo(p));
	take_a_fork(p);
	pthread_mutex_lock(&p->data->locked);
	p->last_meal = micro_sec_time();
	p->ate_times++;
	pthread_mutex_unlock(&p->data->locked);
	usleep(p->data->args.time2eat * 1000);
	unlock_forks(p);
	if (end_eating(p))
		return (1);
	return (0);
}
