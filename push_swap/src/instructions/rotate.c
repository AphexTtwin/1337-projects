/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:17:29 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 16:18:09 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void	rotatet(t_stack *stack)
{
	t_list	*first;
	t_list	*last;

	if (stack->length < 2)
		return ;
	first = stack->list;
	last = stack->list;
	while (last->next)
		last = last->next;
	stack->list = first->next;
	last->next = first;
	first->next = NULL;
}

void	ra(t_object *obj)
{
	rotatet(&obj->stack_a);
	ft_printf("%s\n", "ra");
}

void	rb(t_object *obj)
{
	rotatet(&obj->stack_b);
	ft_printf("%s\n", "rb");
}

void	rr(t_object *obj)
{
	rotatet(&obj->stack_a);
	rotatet(&obj->stack_b);
	ft_printf("%s\n", "rr");
}
