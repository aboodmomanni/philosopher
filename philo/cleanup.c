/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@amman.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 01:35:40 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/15 02:15:25 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	clean(t_shared_data *data, int num_of_init_forks)
{
	int	i;

	i = -1;
	if (data->forks)
	{
		while (++i < num_of_init_forks)
			pthread_mutex_destroy(&data->forks[i]);
	}
	if (data->lockedflag)
		pthread_mutex_destroy(&data->locked);
	if (data->actionflag)
		pthread_mutex_destroy(&data->actions);
	if (data->forks)
		free(data->forks);
	if (data->philos)
		free(data->philos);
	return (1);
}
