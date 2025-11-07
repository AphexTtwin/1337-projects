/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:28:19 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 21:44:40 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"
/* Update PWD/OLDPWD after successful chdir. newpwd is malloc'd by getcwd. */
static int	set_pwd_vars(t_env *env, char *oldpwd, char *logical_pwd, t_gc *gc)
{
	char	*newpwd;

	newpwd = getcwd(NULL, 0);
	if (newpwd != NULL)
	{
		if (oldpwd)
			update_env(env, "OLDPWD", oldpwd, gc);
		update_env(env, "PWD", newpwd, gc);
		free(newpwd);
		return (0);
	}
	perror_fn("getcwd", NULL);
	if (oldpwd)
		update_env(env, "OLDPWD", oldpwd, gc);
	if (logical_pwd)
		update_env(env, "PWD", logical_pwd, gc);
	return (0);
}

/* Check for too many arguments: print message and return 1 if too many. */
static int	check_too_many_args(char **args)
{
	if (args[1] && args[2])
	{
		ft_putendl_fd("cd: too many arguments", 2);
		return (1);
	}
	return (0);
}

/* Resolve the target directory:
 * - if no arg or empty arg -> HOME from env (GC-managed)
 * - else duplicate arg into GC (gc_strdup)
 * Returns NULL on error (and prints message).
 */
static char	*resolve_target(char **args, t_env *env, t_gc *gc)
{
	char	*target;

	if (!args[1] || ft_strlen(args[1]) == 0)
	{
		target = get_env_value(env, "HOME", gc);
		if (!target)
		{
			ft_putendl_fd("cd: HOME not set", 2);
			return (NULL);
		}
	}
	else
		target = gc_strdup(gc, args[1]);
	return (target);
}

/* Perform chdir and update PWD/OLDPWD appropriately. */
static int	do_chdir_and_update(char *target, t_env *env, char *oldpwd,
		t_gc *gc)
{
	if (chdir(target) != 0)
	{
		perror_fn("cd", target);
		return (1);
	}
	return (set_pwd_vars(env, oldpwd, target, gc));
}

/* Main builtin_cd split into small helpers to respect norm rules. */
int	builtin_cd(char **args, t_env *env, t_gc *gc)
{
	char	*oldpwd;
	char	*target;
	int		ret;

	if (check_too_many_args(args))
		return (1);
	oldpwd = get_env_value(env, "PWD", gc);
	target = resolve_target(args, env, gc);
	if (!target)
		return (1);
	ret = do_chdir_and_update(target, env, oldpwd, gc);
	return (ret);
}
