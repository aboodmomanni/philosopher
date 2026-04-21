/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalmoman <aalmoman@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 15:43:00 by aalmoman          #+#    #+#             */
/*   Updated: 2026/04/16 15:23:18 by aalmoman         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <unistd.h>
# include <stdio.h>
# include <stdlib.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_fork
{
	int				left;
	int				right;
}					t_fork;

typedef struct s_philo
{
	int							id;
	t_fork						forks;
	long						last_meal;
	int							ate_times;
	struct s_shared_data		*data;
}					t_philo;

typedef struct s_input
{
	int				philos_num;
	int				time2die;
	int				time2eat;
	int				time2sleep;
	int				have2eat;
}					t_input;

typedef struct s_shared_data
{
	t_input				args;
	long				starting_time;
	pthread_mutex_t		locked;
	pthread_mutex_t		*forks;
	pthread_mutex_t		actions;
	int					alive;
	t_philo				*philos;
	int					actionflag;
	int					lockedflag;
}					t_shared_data;

int			ft_isdigit(int i);
int			ft_atoi(const char *nptr);
int			check_args(char **av, int ac);
int			validate(char **av, int ac);
void		eating(t_philo *p);
void		thinking(t_philo *p);
void		sleeping(t_philo *p);
void		get_args(char **args, t_shared_data *data);
long long	time_diff(long long time);
long long	micro_sec_time(void);
int			get_forks(t_shared_data *data, int *n);
int			init_philos(t_shared_data *data);
void		philo_helper_init(t_shared_data *data, int i, int k);
int			clean(t_shared_data *data, int n);
int			died(t_philo *p);
int			end_eating(t_philo	*p);
void		unlock_forks(t_philo *p);
void		take_a_fork(t_philo *p);
int			tea_time(t_philo	*p);
void		*routine(void *args);
void		*monitor_thread(void *args);
void		has_taken_fork(t_philo *p);

#endif
