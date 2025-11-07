/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 14:37:05 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/28 00:15:47 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* Allocate and initialize a new env node (GC-managed copies). */
t_env	*create_env_node_internal(char *key, char *value, t_gc *gc)
{
	t_env	*new;

	new = (t_env *)gc_malloc(gc, sizeof(t_env));
	if (!new)
		return (NULL);
	if (key)
		new->key = gc_strdup(gc, key);
	else
		new->key = NULL;
	if (value)
		new->value = gc_strdup(gc, value);
	else
		new->value = NULL;
	new->next = NULL;
	return (new);
}

/* Append a node to the list (preserve original ordering). */
void	append_env_node(t_env **head, t_env *node)
{
	t_env	*tmp;

	if (!head || !node)
		return ;
	if (*head == NULL)
	{
		*head = node;
		return ;
	}
	tmp = *head;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = node;
}

/* Build the value string from split args (args[1..]). Caller must free. */
static char	*build_value_from_args(char **args)
{
	char	*value;
	char	*temp;
	int		j;

	if (!args || !args[1])
		return (NULL);
	value = ft_strdup(args[1]);
	if (!value)
		return (NULL);
	j = 2;
	while (args[j])
	{
		temp = ft_strjoin(value, "=");
		free(value);
		value = ft_strjoin(temp, args[j]);
		free(temp);
		j++;
	}
	return (value);
}

/* Process a single envp entry string and append node to env_list. */
static void	process_one_env_entry(char *entry, t_env **env_list, t_gc *gc)
{
	char	**args;
	char	*key;
	char	*value;

	args = ft_split(entry, '=');
	if (!args || !args[0])
	{
		freeeargs(args, NULL);
		return ;
	}
	key = args[0];
	value = build_value_from_args(args);
	creat_list(env_list, key, value, gc);
	freeeargs(args, NULL);
	if (value)
		free(value);
}

/* Initialize environment list from envp; preserves original logic/ownership. */
t_env	*env_init(char **envp, t_gc *gc)
{
	t_env	*env_list;
	int		i;

	i = 0;
	env_list = NULL;
	if (!envp)
		return (NULL);
	while (envp[i])
	{
		process_one_env_entry(envp[i], &env_list, gc);
		i++;
	}
	return (env_list);
}
