/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit_bultin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 05:36:11 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 04:46:14 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Cleanup and exit with code */
static void	cleanup_and_exit(t_gc *gc, int code)
{
	rl_clear_history();
	gc_free_all(gc);
	exit(code);
}

/* Print numeric-argument error and exit(255) after cleanup */
static void	numeric_arg_error_and_exit(char *arg, t_gc *gc)
{
	ft_putstr_fd("minishell: exit: ", 2);
	if (arg)
		ft_putstr_fd(arg, 2);
	ft_putendl_fd(": numeric argument required", 2);
	cleanup_and_exit(gc, 255);
}

/* Return 1 if s is a valid integer string: optional + or - then digits only */
static int	is_numeric_arg(const char *s)
{
	int	i;

	if (!s || !*s)
		return (0);
	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit((int)s[i]))
			return (0);
		i++;
	}
	return (1);
}

/* Main builtin_exit: small,
	uses helpers above; no overflow handling required. */
int	builtin_exit(char **args, t_env *env, t_gc *gc)
{
	int	val;

	(void)env;
	printf("exit\n");
	if (!args[1])
		cleanup_and_exit(gc, get_exit_status() & 0xFF);
	if (args[2])
	{
		ft_putendl_fd("exit: too many arguments", 2);
		return (1);
	}
	if (!is_numeric_arg(args[1]))
		numeric_arg_error_and_exit(args[1], gc);
	val = ft_atoi(args[1]);
	cleanup_and_exit(gc, (int)(val & 0xFF));
	return (0);
}
