/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:17:24 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 19:03:52 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void	push(t_stack *stack_from, t_stack *stack_to, char *instruction)
{
	t_list	*tmp;

	if (!stack_from->list)
		return ;
	tmp = stack_from->list->next;
	stack_from->list->next = NULL;
	ft_lstadd_front(&stack_to->list, stack_from->list);
	stack_from->list = tmp;
	stack_from->length--;
	stack_to->length++;
	ft_printf("%s\n", instruction);
}

void	pa(t_object *obj)
{
	push(&obj->stack_b, &obj->stack_a, "pa");
}

void	pb(t_object *obj)
{
	push(&obj->stack_a, &obj->stack_b, "pb");
}
