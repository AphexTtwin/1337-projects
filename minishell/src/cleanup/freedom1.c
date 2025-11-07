/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   freedom1.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 00:13:53 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 21:49:04 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	freeeargs(char **args, char *line)
{
	int	i;

	i = 0;
	if (args != NULL)
	{
		while (args[i] != NULL)
		{
			free(args[i]);
			i++;
		}
		free(args);
	}
	if (line != NULL)
	{
		free(line);
	}
}

void	free_env_array(char **env_array)
{
	int	i;

	i = 0;
	while (env_array[i])
		free(env_array[i++]);
	free(env_array);
}
