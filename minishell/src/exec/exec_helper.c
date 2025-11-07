/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_helper.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 23:00:14 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/28 03:04:41 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* If command contains a '/', try that path directly. */
static char	*check_direct_path(t_command *cmd, t_gc *gc)
{
	if (!cmd || !cmd->args || !cmd->args[0])
		return (NULL);
	if (ft_strchr(cmd->args[0], '/'))
	{
		if (access(cmd->args[0], X_OK) == 0)
			return (gc_strdup(gc, cmd->args[0]));
		return (NULL);
	}
	return (NULL);
}

/* Search an argv[0] inside an array of PATH entries. 
Returns GC string or NULL. */
static char	*search_in_paths(char **paths, t_command *cmd, t_gc *gc)
{
	int		j;
	char	*temp;
	char	*full_path;

	j = 0;
	while (paths && paths[j])
	{
		temp = gc_strjoin(gc, paths[j], "/");
		full_path = gc_strjoin(gc, temp, cmd->args[0]);
		if (access(full_path, X_OK) == 0)
			return (full_path);
		full_path = NULL;
		j++;
	}
	return (NULL);
}

/* Find executable either as direct path or by searching PATH. */
char	*find_executable(t_command *cmd, t_env *env_list, t_gc *gc)
{
	char	*path;
	char	**paths;

	if (!cmd)
		return (NULL);
	if (check_direct_path(cmd, gc))
		return (check_direct_path(cmd, gc));
	path = get_env_value(env_list, "PATH", gc);
	if (!path || path[0] == '\0')
		path = "/bin:/usr/bin";
	paths = gc_split(gc, path, ':');
	return (search_in_paths(paths, cmd, gc));
}

/* Execute external command in child. Exits on failure with mapped codes. */
void	execute_command_struct(t_command *cmd, t_env *env_list, t_gc *gc)
{
	char	*full_path;
	char	**envp;

	full_path = find_executable(cmd, env_list, gc);
	if (!full_path)
	{
		ft_putstr_fd("minishell: command not found: ", 2);
		if (cmd && cmd->args && cmd->args[0])
			ft_putendl_fd(cmd->args[0], 2);
		exit(127);
	}
	envp = env_list_to_array(env_list, gc);
	execve(full_path, cmd->args, envp);
	if (errno == EACCES)
		exit(126);
	perror("execve");
	exit(127);
}

/* Dispatch builtin name to implementation (returns exec code 
or -1 to exec external). */
int	dispatch_builtin(t_command *cmd, t_env *env, t_gc *gc)
{
	if (!cmd || !cmd->args || !cmd->args[0])
		return (0);
	if (ft_strcmp(cmd->args[0], "exit") == 0)
		return (builtin_exit(cmd->args, env, gc));
	if (ft_strcmp(cmd->args[0], "cd") == 0)
		return (builtin_cd(cmd->args, env, gc));
	if (ft_strcmp(cmd->args[0], "echo") == 0)
		return (builtin_echo(cmd->args));
	if (ft_strcmp(cmd->args[0], "pwd") == 0)
		return (builtin_pwd(cmd->args));
	if (ft_strcmp(cmd->args[0], "env") == 0)
		return (builtin_env(env));
	if (ft_strcmp(cmd->args[0], "export") == 0)
		return (builtin_export(&env, cmd->args, gc));
	if (ft_strcmp(cmd->args[0], "unset") == 0)
		return (builtin_unset(&env, cmd->args));
	return (-1);
}
