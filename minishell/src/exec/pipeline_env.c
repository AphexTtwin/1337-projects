/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipeline_env.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 21:54:03 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 23:55:13 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Count the number of entries in env list */
int	env_size(t_env *env)
{
	int	size;

	size = 0;
	while (env)
	{
		size++;
		env = env->next;
	}
	return (size);
}

/* Convert env linked-list to an array of "KEY=VALUE" strings (GC-managed) */
char	**env_list_to_array(t_env *env, t_gc *gc)
{
	int		size;
	char	**env_array;
	int		i;
	char	*tmp;
	char	*tmp_key_value;

	if (!gc)
		return (NULL);
	size = env_size(env);
	env_array = gc_malloc(gc, sizeof(char *) * (size + 1));
	if (!env_array)
		return (NULL);
	i = 0;
	while (env)
	{
		tmp = gc_strjoin(gc, env->key, "=");
		tmp_key_value = gc_strjoin(gc, tmp, env->value);
		env_array[i++] = tmp_key_value;
		env = env->next;
	}
	env_array[i] = NULL;
	return (env_array);
}
