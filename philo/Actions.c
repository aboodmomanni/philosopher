/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/14 16:52:23 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 15:37:23 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	eating(t_philo *p)
{
	pthread_mutex_lock(&p->data->locked);
	if (p->data->alive)
		printf("%lld %d is eating\n", micro_sec_time() - p->data->starting_time,
			p->id);
	pthread_mutex_unlock(&p->data->locked);
}

void	thinking(t_philo *p)
{
	pthread_mutex_lock(&p->data->locked);
	if (p->data->alive)
		printf("%lld %d is thinking\n", micro_sec_time()
			- p->data->starting_time, p->id);
	pthread_mutex_unlock(&p->data->locked);
}

void	sleeping(t_philo *p)
{
	pthread_mutex_lock(&p->data->locked);
	if (p->data->alive)
		printf("%lld %d is sleeping\n", micro_sec_time()
			- p->data->starting_time, p->id);
	pthread_mutex_unlock(&p->data->locked);
}

int	died(t_philo *p)
{
	pthread_mutex_lock(&p->data->locked);
	if (!p->data->alive)
	{
		pthread_mutex_unlock(&p->data->locked);
		return (1);
	}
	if (time_diff(p->last_meal) > p->data->args.time2die)
	{
		p->data->alive = 0;
		printf("%lld %d died\n", micro_sec_time() - p->data->starting_time,
			p->id);
		pthread_mutex_unlock(&p->data->locked);
		return (1);
	}
	pthread_mutex_unlock(&p->data->locked);
	return (0);
}

void	has_taken_fork(t_philo *p)
{
	pthread_mutex_lock(&p->data->locked);
	if (p->data->alive)
		printf("%lld %d has taken a fork\n", micro_sec_time()
			- p->data->starting_time, p->id);
	pthread_mutex_unlock(&p->data->locked);
}
