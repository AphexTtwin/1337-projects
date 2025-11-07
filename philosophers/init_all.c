/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_all.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:00:06 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/16 18:21:01 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	how_to_use_programe(void)
{
	printf("Error: invalid argument(s)\n");
	printf("1--> for philos\n");
	printf("2--> Time to die \n");
	printf("3--> Time to eat \n");
	printf("4--> Time to sleep \n");
	printf("5--> Meals required  'optional' \n");
}

static void	use_only_nums(void)
{
	printf("USE ONLY NUMBERS OK !\n");
}

static int	check_valid_nums(char **args)
{
	int	i;
	int	j;

	i = 1;
	while (args[i] != NULL)
	{
		j = 0;
		while (args[i][j] != '\0')
		{
			if (!ft_isdigit(args[i][j]))
				return (0);
			j++;
		}
		i++;
	}
	return (1);
}

static void	parse_arguments(t_table *table, int ac, char **av)
{
	table->nbr_philos = ft_atoi(av[1]);
	table->time_to_die = ft_atoi(av[2]);
	table->time_to_eat = ft_atoi(av[3]);
	table->time_to_sleep = ft_atoi(av[4]);
	if (ac == MAX_ARGS)
		table->max_meals = ft_atoi(av[5]);
	else
		table->max_meals = NO_MEAL_LIMIT;
}

int	init_all(t_table *table, int ac, char **av)
{
	if (ac != MIN_ARGS && ac != MAX_ARGS)
		return (how_to_use_programe(), 1);
	if (check_valid_nums(av) == 0)
		return (use_only_nums(), 1);
	parse_arguments(table, ac, av);
	pthread_mutex_init(&table->death_check, NULL);
	pthread_mutex_init(&table->print, NULL);
	if (table->nbr_philos <= 0 || table->time_to_die <= 0
		|| table->time_to_eat <= 0 || table->time_to_sleep <= 0
		|| (ac == MAX_ARGS && table->max_meals <= 0))
	{
		printf("Error: invalid argument(s)\n");
		pthread_mutex_destroy(&table->death_check);
		pthread_mutex_destroy(&table->print);
		return (1);
	}
	return (0);
}
