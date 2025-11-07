/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:17:27 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 16:17:51 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void	reverse_rotate(t_stack *stack)
{
	t_list	*last;
	t_list	*second_last;

	if (stack->length < 2)
		return ;
	second_last = NULL;
	last = stack->list;
	while (last->next)
	{
		second_last = last;
		last = last->next;
	}
	last->next = stack->list;
	stack->list = last;
	second_last->next = NULL;
}

void	rra(t_object *obj)
{
	reverse_rotate(&obj->stack_a);
	ft_printf("rra\n");
}

void	rrb(t_object *obj)
{
	reverse_rotate(&obj->stack_b);
	ft_printf("rrb\n");
}

void	rrr(t_object *obj)
{
	if (obj->stack_a.length > 1)
		reverse_rotate(&obj->stack_a);
	if (obj->stack_b.length > 1)
		reverse_rotate(&obj->stack_b);
	ft_printf("rrr\n");
}
