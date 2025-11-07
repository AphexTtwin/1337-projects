/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philos.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:09 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/16 18:56:34 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	init_forks_mutex(pthread_mutex_t *forks, int nbr_philos)
{
	int	i;

	i = 0;
	while (i < nbr_philos)
	{
		pthread_mutex_init(&forks[i], NULL);
		i++;
	}
}

t_philo	*init_philos(t_table *table, pthread_mutex_t *forks)
{
	t_philo	*philos;
	int		i;

	i = 0;
	philos = malloc(sizeof(t_philo) * table->nbr_philos);
	if (!philos)
		return (NULL);
	while (i < table->nbr_philos)
	{
		philos[i].id = i + 1;
		philos[i].table = table;
		philos[i].meals_remaining = table->max_meals;
		i++;
	}
	init_forks_mutex(forks, table->nbr_philos);
	i = 0;
	while (i < table->nbr_philos)
	{
		pthread_mutex_init(&philos[i].safe_last_meal_access, NULL);
		philos[i].left_fork = &forks[i];
		philos[i].right_fork = &forks[(i + 1) % table->nbr_philos];
		i++;
	}
	return (philos);
}
