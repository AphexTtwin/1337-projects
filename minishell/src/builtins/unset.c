/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:29:19 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/26 05:03:51 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/*
 * Remove an env node from the list without freeing its memory.
 * The node/key/value are GC-managed (allocated via gc_malloc / gc_strdup),
 * so do not free them here — simply unlink the node and return.
 */
static void	delete_env_node(t_env **head, const char *key)
{
	t_env	*cur;
	t_env	*prv;

	prv = NULL;
	cur = *head;
	while (cur)
	{
		if (cur->key && key && ft_strcmp(cur->key, key) == 0)
		{
			if (!prv)
				*head = cur->next;
			else
				prv->next = cur->next;
			return ;
		}
		prv = cur;
		cur = cur->next;
	}
}

int	builtin_unset(t_env **env_list, char **args)
{
	int	j;

	j = 1;
	while (args[j])
	{
		delete_env_node(env_list, args[j]);
		j++;
	}
	return (0);
}
