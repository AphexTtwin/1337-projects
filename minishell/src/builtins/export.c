/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 14:18:25 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 19:05:10 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	is_valid_identifier(char *str)
{
	if (str[0] == '(' || str[0] == ')')
	{
		printf("bash: syntax error near unexpected token `%s'\n", str);
		return (1);
	}
	else if (ft_isalpha(str[0]) == 0)
	{
		printf("export: `%s': not a valid identifier\n", str);
		return (1);
	}
	return (0);
}

// void	update_env(t_env *env_list, char *key, char *value, t_gc *gc)
// {
// 	while (env_list)
// 	{
// 		if (ft_strcmp(env_list->key,key) == 0)
// 		{
// 			env_list->value = gc_strdup(gc, value);
// 			return ;
// 		}
// 		env_list = env_list->next;
// 	}
// }

/* Find key; if found replace node->value with a gc_strdup of the new value.
 * If not found, append a new node (creat_list already uses GC).
 * NOTE: Do NOT free old node->value (it's GC-managed). */
void	update_env(t_env *env_list, char *key, char *value, t_gc *gc)
{
	t_env	*cur;

	if (!key)
		return ;
	cur = env_list;
	while (cur)
	{
		if (cur->key && ft_strcmp(cur->key, key) == 0)
		{
			if (value)
				cur->value = gc_strdup(gc, value);
			else
				cur->value = NULL;
			return ;
		}
		if (!cur->next)
			break ;
		cur = cur->next;
	}
	if (env_list)
		creat_list(&env_list, key, value, gc);
}

int	exists_in_env(t_env *env_list, char *key)
{
	while (env_list)
	{
		if (key == NULL && env_list->key == NULL)
			return (1);
		if (key != NULL && env_list->key != NULL && ft_strcmp(env_list->key,
				key) == 0)
			return (1);
		env_list = env_list->next;
	}
	return (0);
}

static int	handle_export_arg(t_env **env_list, char *arg, t_gc *gc)
{
	char	*key;
	char	*value;

	key = ft_str_key(arg);
	if (key && *key && is_valid_identifier(key))
	{
		free(key);
		return (1);
	}
	value = ft_strchr(arg, '=');
	if (!value)
	{
		if (!exists_in_env(*env_list, arg))
			creat_list(env_list, arg, NULL, gc);
	}
	else
	{
		value++;
		if (exists_in_env(*env_list, key))
			update_env(*env_list, key, value, gc);
		else
			creat_list(env_list, key, value, gc);
	}
	free(key);
	return (0);
}

int	builtin_export(t_env **env_list, char **args, t_gc *gc)
{
	int	i;
	int	exii;

	i = 1;
	exii = 0;
	if (!args[1])
		return (print_exported_vars(*env_list), 0);
	while (args[i])
	{
		exii = handle_export_arg(env_list, args[i], gc);
		i++;
	}
	return (exii);
}
