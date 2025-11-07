/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philos_routine.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:14 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/15 15:36:42 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	take_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d has taken left fork\n", get_time() - philo->table->time,
		philo->id);
	pthread_mutex_unlock(&philo->table->print);
	pthread_mutex_lock(philo->right_fork);
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d has taken right fork\n", get_time() - philo->table->time,
		philo->id);
	pthread_mutex_unlock(&philo->table->print);
}

static void	eat_meal(t_philo *philo)
{
	philo->last_meal_time = get_time();
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d is eating\n", get_time() - philo->table->time, philo->id);
	pthread_mutex_unlock(&philo->table->print);
	if (philo->table->max_meals != -1)
	{
		pthread_mutex_lock(&philo->safe_last_meal_access);
		philo->meals_remaining--;
		pthread_mutex_unlock(&philo->safe_last_meal_access);
	}
	my_usleep(philo->table->time_to_eat);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	sleep_and_think(t_philo *philo)
{
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d is sleeping\n", get_time() - philo->table->time, philo->id);
	pthread_mutex_unlock(&philo->table->print);
	my_usleep(philo->table->time_to_sleep);
	pthread_mutex_lock(&philo->table->print);
	printf("%lld %d is thinking\n", get_time() - philo->table->time, philo->id);
	pthread_mutex_unlock(&philo->table->print);
}

void	routine(t_philo *philo)
{
	while (1)
	{
		take_forks(philo);
		eat_meal(philo);
		sleep_and_think(philo);
	}
}
