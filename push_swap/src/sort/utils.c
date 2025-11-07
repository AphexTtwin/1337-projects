/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 16:04:53 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 16:25:09 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

/*
 * initial_or_second_part: Scans the first half of the stack.
 * Ensure that stack.length is correctly updated during operations.
 */
int	initial_or_second_part(t_stack stack, int target)
{
	t_list	*list;
	int		size;

	list = stack.list;
	size = stack.length / 2;
	while (size--)
	{
		if (get_item_index(list) == target)
			return (1);
		list = list->next;
	}
	return (2);
}

/*
 * is_sorted: Verifies whether the stack is sorted.
 * Initializing tmp to 0 assumes that indices start at a value >= 0.
 * If your indices may start at 0 or negative values, initialize tmp to a value
 * that does not interfere with the order (for example, INT_MIN).
 */
int	is_sorted(t_list *lst)
{
	int	tmp;

	tmp = 0;
	while (lst)
	{
		if (get_item_index(lst) < tmp)
			return (0);
		tmp = get_item_index(lst);
		lst = lst->next;
	}
	return (1);
}

/*
 * get_first_index: Returns the index of the first element.
 */
int	get_first_index(t_stack stack)
{
	return (((t_item *)stack.list->content)->index);
}

/*
 * get_last_index: Returns the index of the last element.
 */
int	get_last_index(t_stack stack)
{
	return (((t_item *)ft_lstlast(stack.list)->content)->index);
}

/*
 * get_item_index: Returns the index stored in a node.
 */
int	get_item_index(t_list *node)
{
	return (((t_item *)node->content)->index);
}
