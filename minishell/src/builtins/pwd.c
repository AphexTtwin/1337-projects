/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:26:55 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 21:47:49 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_pwd(char **args)
{
	char	*cwd;

	(void)args;
	cwd = getcwd(NULL, 0);
	if (cwd)
	{
		ft_putendl_fd(cwd, 1);
		free(cwd);
		return (0);
	}
	perror("pwd");
	return (1);
}

// int builtin_pwd(char **args)
// {
// 	(void)args;
// 	char *buffer;

// 	buffer = NULL;
// 	buffer = getcwd(NULL, 0);
// 	if (buffer)
// 	{
// 		printf("%s\n", buffer);
// 		free(buffer);
// 		return (0);
// 	}
// 	if (!buffer)
// 		write(2,
			// "Minishell: pwd: error retrieving current directory
			// : getcwd: cannot access parent directories: No 
			// such file or directory\n",
			// 120);
// 	return (1);
// }