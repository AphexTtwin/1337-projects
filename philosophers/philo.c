/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:03 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/16 18:16:24 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long long	get_time(void)
{
	struct timeval	time;

	gettimeofday(&time, NULL);
	return (((time.tv_sec * 1000) + (time.tv_usec * 0.001)));
}

void	my_usleep(long long n)
{
	long long	t;

	t = get_time();
	while (get_time() - t < n)
		usleep(100);
}

void	mutex_blower(pthread_mutex_t *forks, t_table *table, t_philo *philos)
{
	int	i;

	i = 0;
	while (i < table->nbr_philos)
	{
		pthread_mutex_destroy(&forks[i]);
		i++;
	}
	pthread_mutex_destroy(&table->print);
	pthread_mutex_destroy(&table->death_check);
	i = 0;
	while (i < table->nbr_philos)
	{
		pthread_mutex_destroy(&philos[i].safe_last_meal_access);
		i++;
	}
	free(forks);
	free(philos);
	free(table);
}

int	main(int ac, char **av)
{
	t_table			*table;
	pthread_mutex_t	*forks;
	t_philo			*philos;

	table = malloc(sizeof(t_table));
	if (!table)
		return (1);
	if (init_all(table, ac, av) != 0)
		return (1);
	forks = malloc(sizeof(pthread_mutex_t) * table->nbr_philos);
	if (!forks)
		return (free(table), 1);
	philos = init_philos(table, forks);
	if (!philos)
		return (free(table), free(forks), 1);
	threads_creation(philos);
	mutex_blower(forks, table, philos);
	return (0);
}
