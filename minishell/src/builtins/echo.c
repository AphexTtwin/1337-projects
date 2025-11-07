/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:26:37 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 04:50:31 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// static int	is_all_n(const char *s)
// {
// 	int	i;

// 	if (!s || ft_strncmp(s, "-n", 2) != 0)
// 		return (0);
// 	i = 2;
// 	while (s[i] == 'n')
// 		i++;
// 	return (s[i] == '\0');
// }

// static int	parse_n_flags(char **args, int *start)
// {
// 	int	j;
// 	int	seen;

// 	j = 1;
// 	seen = 0;
// 	while (args[j] && is_all_n(args[j]))
// 	{
// 		seen = 1;
// 		j++;
// 	}
// 	*start = j;
// 	return (seen);
// }
int	check_for_n(char **args, int *start_index)
{
	int	j;
	int	k;

	j = 1;
	while (args[j])
	{
		if (ft_strncmp(args[j], "-n", 2) == 0)
		{
			k = 2;
			while (args[j][k] == 'n')
				k++;
			if (args[j][k] != '\0')
				break ;
			j++;
		}
		else
			break ;
	}
	*start_index = j;
	if (j > 1)
		return (1);
	return (0);
}

int	builtin_echo(char **args)
{
	int	i;
	int	no_nl;

	if (!args[1])
	{
		ft_putchar_fd('\n', 1);
		return (0);
	}
	no_nl = check_for_n(args, &i);
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (!no_nl)
		ft_putchar_fd('\n', 1);
	return (0);
}
