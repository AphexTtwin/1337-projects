/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_split.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:32:41 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 00:14:20 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_split(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

char	*get_env_value(t_env *env_list, char *arg, t_gc *gc)
{
	while (env_list)
	{
		if (env_list->key && ft_strcmp(env_list->key, arg) == 0)
			return (gc_strdup(gc, env_list->value));
		env_list = env_list->next;
	}
	return (NULL);
}

void	print_exported_vars(t_env *env_list)
{
	while (env_list)
	{
		if (env_list->key)
		{
			printf("declare -x %s", env_list->key);
			if (env_list->value)
				printf("=\"%s\"", env_list->value);
			printf("\n");
		}
		env_list = env_list->next;
	}
}

/* Public API (kept name): create 
and append a new env node using GC. */
void	creat_list(t_env **head, char *key, char *value, t_gc *gc)
{
	t_env	*new;

	new = create_env_node_internal(key, value, gc);
	if (!new)
		return ;
	append_env_node(head, new);
}

/* Loop over commands, fork children, and return 0 on success. */
int	run_children_loop(t_run_ctx *rctx)
{
	int	i;
	int	pipefd[2];

	*(rctx->tmpfd) = -1;
	i = 0;
	while (i < rctx->pipeline->cmd_count)
	{
		if (run_loop_iteration(rctx, i, pipefd) != 0)
			return (1);
		i++;
	}
	return (0);
}
