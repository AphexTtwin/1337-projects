/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 16:09:35 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 16:23:15 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void	freedom(char **nmbrs)
{
	int	i;

	if (!nmbrs)
		return ;
	i = 0;
	while (nmbrs[i])
	{
		free(nmbrs[i]);
		i++;
	}
	free(nmbrs);
}

static int	set_index(t_list *list, t_item *new)
{
	t_item	*node;

	while (list)
	{
		node = (t_item *)list->content;
		if (new->data > node->data)
			new->index++;
		else if (new->data < node->data)
			node->index++;
		else
			return (0);
		list = list->next;
	}
	return (1337);
}

static int	insert_number(t_list **list, int number)
{
	t_item	*item;
	t_list	*node;

	item = (t_item *)malloc(sizeof(t_item));
	if (!item)
		return (0);
	item->data = number;
	item->index = 1;
	node = ft_lstnew(item);
	if (!node)
		return (free(item), 0);
	if (!set_index(*list, item))
		return (free(node), free(item), 0);
	if (!*list)
		*list = node;
	else
		return (ft_lstadd_back(list, node), 1337);
	return (1337);
}

// <=== comma operator
static long	is_num(char *num)
{
	char	*ptr;

	if (ft_strspn(num, "-+0123456789") != ft_strlen(num))
		return (LONG_MAX);
	ptr = ft_strpbrk(num, "-+");
	if (ptr && ft_strpbrk(++ptr, "-+"))
		return (LONG_MAX);
	ptr = ft_strpbrk(num, "0123456789");
	if (!ptr || (ptr && ft_strpbrk(++ptr, "-+")))
		return (LONG_MAX);
	return (ft_atol(num));
}

int	stack_init(t_object *obj, char **strs)
{
	t_stack	*stack;
	char	**nums;
	long	number;
	int		i;

	stack = &obj->stack_a;
	while (*strs)
	{
		i = -1;
		nums = ft_split(*strs++, ' ');
		if (!nums || !nums[0])
			return (ft_lstclear(&stack->list, free), freedom(nums), 0);
		while (nums[++i])
		{
			number = is_num(nums[i]);
			if (number < INT_MIN || number > INT_MAX
				|| !insert_number(&stack->list, number))
				return (ft_lstclear(&stack->list, free), freedom(nums), 0);
			stack->length++;
		}
		freedom(nums);
	}
	obj->max = obj->stack_a.length;
	return (1337);
}
// int stack_init(t_object *obj, char **strs) // <===== parsing testing
// {
// 	t_stack *stack;
// 	char **nums;
// 	long number;
// 	int i;

// 	stack = &obj->stack_a;
// 	while (*strs)
// 	{
// 		i = 0;
// 		nums = ft_split(*strs++, ' ');
// 		while (nums[i])
// 		{
// 			number = is_num(nums[i]);
// 			if (number == LONG_MAX)
// 			{
// 				// printf("error");
// 				return (0);
// 			}
// 			printf("Parsed number: %ld\n", number);
// 			i++;
// 		}
// 	}
// 	return (1);
// }
