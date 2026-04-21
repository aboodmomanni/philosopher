/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 01:26:04 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 15:49:14 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	main_helper(t_shared_data *data, int ac, char **av)
{
	data->forks = NULL;
	data->philos = NULL;
	data->lockedflag = 0;
	data->actionflag = 0;
	if (ac != 5 && ac != 6)
	{
		printf("error\n");
		return (1);
	}
	if (!validate(av + 1, ac - 1))
	{
		printf("error\n");
		return (1);
	}
	get_args(av, data);
	data->starting_time = micro_sec_time();
	data->alive = 1;
	return (0);
}

static int	create_philo_threads(t_shared_data *data, pthread_t **philos)
{
	int	i;

	i = -1;
	(*philos) = malloc(sizeof(pthread_t) * data->args.philos_num);
	if (!(*philos))
		return (0);
	while (++i < data->args.philos_num)
	{
		if (pthread_create(&(*philos)[i], NULL, routine, &data->philos[i]) != 0)
		{
			while (--i >= 0)
				pthread_join((*philos)[i], NULL);
			free(*philos);
			*philos = NULL;
			return (0);
		}
	}
	return (1);
}

static void	join_threads(pthread_t monitor, int monitor_created,
			pthread_t *philos_threads, t_shared_data *data)
{
	int	i;

	i = 0;
	if (monitor_created)
		pthread_join(monitor, NULL);
	while (i < data->args.philos_num)
	{
		pthread_join(philos_threads[i], NULL);
		i++;
	}
}

static int	run_sim(t_shared_data *data, int *num_of_forks,
			pthread_t **philo_threads, pthread_t *monitor)
{
	if (pthread_mutex_init(&data->locked, NULL) != 0)
		return (1);
	data->lockedflag = 1;
	if (pthread_mutex_init(&data->actions, NULL) != 0)
		return (clean(data, *num_of_forks));
	data->actionflag = 1;
	if (!get_forks(data, num_of_forks))
		return (clean(data, *num_of_forks));
	if (!init_philos(data))
		return (clean(data, *num_of_forks));
	if (!create_philo_threads(data, philo_threads))
		return (clean(data, *num_of_forks));
	if (pthread_create(monitor, NULL, monitor_thread, data) != 0)
	{
		pthread_mutex_lock(&data->locked);
		data->alive = 0;
		pthread_mutex_unlock(&data->locked);
		join_threads(*monitor, 0, *philo_threads, data);
		free(*philo_threads);
		return (clean(data, *num_of_forks));
	}
	join_threads(*monitor, 1, *philo_threads, data);
	free(*philo_threads);
	clean(data, *num_of_forks);
	return (0);
}

int	main(int ac, char **av)
{
	t_shared_data	data;
	int				num_of_forks;
	pthread_t		*philo_threads;
	pthread_t		monitor;

	num_of_forks = 0;
	philo_threads = NULL;
	if (main_helper(&data, ac, av))
		return (1);
	return (run_sim(&data, &num_of_forks, &philo_threads, &monitor));
}
