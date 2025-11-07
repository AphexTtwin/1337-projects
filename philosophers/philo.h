/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:11 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/16 18:28:10 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <sys/time.h>

# define MIN_ARGS 5
# define MAX_ARGS 6
# define NO_MEAL_LIMIT -1
# define INT_MAX 2147483647

typedef struct s_table	t_table;
typedef struct s_philo
{
	int				id;
	int				meals_remaining ;
	long			last_meal_time;
	int				philos_num;
	int				filo_num;
	// long time;
	pthread_mutex_t	safe_last_meal_access;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_table			*table;
	pthread_t		thread;
}	t_philo;

typedef struct s_table
{
	int				nbr_philos;
	int				time_to_die;
	int				time_to_eat;
	int				time_to_sleep;
	int				max_meals;
	long			time;
	// int has_died;
	// int simulation_ended;
	// long start_time;
	// int someone_died;
	pthread_mutex_t	print;
	pthread_mutex_t	death_check;
	// pthread_mutex_t *forks;
	t_philo			*philos;
}	t_table;

int			init_all(t_table *table, int argc, char **argv);
int			ft_atoi(const char *str);
int			ft_isdigit(int c);
int			threads_creation(t_philo *philos);
void		routine(t_philo *philo);
void		my_usleep(long long n);
long long	get_time(void);
t_philo		*init_philos(t_table *table, pthread_mutex_t *forks);

#endif
