/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_builtin.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:27:36 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 04:50:33 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// int	builtin_env(t_env *env)
// {
// 	while (env)
// 	{
// 		if (env->key && env->value)
// 		{
// 			ft_putstr_fd(env->key, 1);
// 			ft_putchar_fd('=', 1);
// 			ft_putendl_fd(env->value, 1);
// 		}
// 		env = env->next;
// 	}
// 	return (0);
// }
int	builtin_env(t_env *env_list)
{
	while (env_list)
	{
		if (env_list->key && env_list->value)
			printf("%s=%s\n", env_list->key, env_list->value);
		env_list = env_list->next;
	}
	return (0);
}
