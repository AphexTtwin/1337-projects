/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_creation.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:17 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/16 16:05:34 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	how_much_to_eat(t_philo *philo, int *i, int philos_num,
		int *filo_num)
{
	if (*i >= philos_num)
		*i = 0;
	pthread_mutex_lock(&philo[*i].safe_last_meal_access);
	if (philo[*i].meals_remaining == 0)
	{
		philo[*i].meals_remaining--;
		*filo_num = *filo_num - 1;
	}
	pthread_mutex_unlock(&philo[*i].safe_last_meal_access);
	if (*filo_num == 0)
	{
		pthread_mutex_lock(&philo->table->print);
		pthread_mutex_unlock(&philo->table->death_check);
	}
	*i = *i + 1;
}

static void	*philo_doctor(void *ph)
{
	t_philo	*philo;
	int		i;
	int		id;

	philo = (t_philo *)ph;
	philo->philos_num = philo->table->nbr_philos;
	philo->filo_num = philo->table->nbr_philos;
	i = 0;
	id = philo->id;
	while (1)
	{
		if (philo->table->max_meals != -1 && id == 1)
			how_much_to_eat(philo, &i, philo->philos_num, &philo->filo_num);
		pthread_mutex_lock(&philo->safe_last_meal_access);
		if (get_time() - philo->last_meal_time >= philo->table->time_to_die)
		{
			pthread_mutex_lock(&philo->table->print);
			printf("%lld %d died\n", get_time() - philo->table->time,
				philo->id);
			pthread_mutex_unlock(&philo->table->death_check);
		}
		pthread_mutex_unlock(&philo->safe_last_meal_access);
		usleep(200);
	}
}

static void	*philosopher_thread(void *ph)
{
	t_philo		*philo;
	pthread_t	t1;

	philo = (t_philo *)ph;
	pthread_mutex_lock(&philo->safe_last_meal_access);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->safe_last_meal_access);
	if (pthread_create(&t1, NULL, &philo_doctor, ph) != 0)
		return (NULL);
	if (philo->id % 2)
	{
		pthread_mutex_lock(&philo->table->print);
		printf("%d %d is thinking\n", 0, philo->id);
		pthread_mutex_unlock(&philo->table->print);
		usleep(10000);
	}
	pthread_mutex_lock(&philo->safe_last_meal_access);
	philo->last_meal_time = get_time();
	pthread_mutex_unlock(&philo->safe_last_meal_access);
	routine(philo);
	return (NULL);
}

int	threads_creation(t_philo *philos)
{
	int	num_of_philos;
	int	i;

	i = 0;
	num_of_philos = philos->table->nbr_philos;
	philos[0].table->time = get_time();
	while (i < num_of_philos)
	{
		if (pthread_create(&philos[i].thread, NULL, &philosopher_thread,
				&philos[i]) != 0)
			return (0);
		pthread_detach(philos[i].thread);
		i++;
	}
	pthread_mutex_lock(&philos->table->death_check);
	pthread_mutex_lock(&philos->table->death_check);
	return (1);
}
