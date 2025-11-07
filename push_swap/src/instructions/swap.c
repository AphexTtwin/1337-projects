/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 16:17:32 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 16:22:35 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/push_swap.h"

static void	swap_no_print(t_stack *stack, int temp_data, int temp_index)
{
	t_list	*first;
	t_list	*second;
	t_item	*toto;
	t_item	*jhin;

	if (stack->length < 2)
		return ;
	first = stack->list;
	second = stack->list->next;
	toto = (t_item *)first->content;
	jhin = (t_item *)second->content;
	temp_data = toto->data;
	toto->data = jhin->data;
	jhin->data = temp_data;
	temp_index = toto->index;
	toto->index = jhin->index;
	jhin->index = temp_index;
}

void	sa(t_object *obj)
{
	int	temp_data;
	int	temp_index;

	temp_data = 0;
	temp_index = 0;
	swap_no_print(&obj->stack_a, temp_data, temp_index);
	ft_printf("sa\n");
}

void	sb(t_object *obj)
{
	int	temp_data;
	int	temp_index;

	temp_data = 0;
	temp_index = 0;
	swap_no_print(&obj->stack_b, temp_data, temp_index);
	ft_printf("sb\n");
}

void	ss(t_object *obj)
{
	int	temp_data;
	int	temp_index;

	temp_data = 0;
	temp_index = 0;
	swap_no_print(&obj->stack_a, temp_data, temp_index);
	swap_no_print(&obj->stack_b, temp_data, temp_index);
	ft_printf("ss\n");
}

// #include <stdio.h>

// void print_stack(t_list *list)
// {
//     while (list)
//     {
//         t_item *item = (t_item *)list->content;
//         printf("%d ", item->data);
//         list = list->next;
//     }
//     printf("\n");
// }
// int set_index(t_list *list, t_item *new)
// {
// 	t_item *node;

// 	while (list)
// 	{
// 		node = (t_item *)list->content;
// 		if (new->data > node->data)
// 			new->index++;
// 		else if (new->data < node->data)
// 			node->index++;
// 		else
// 			return (0);
// 		list = list->next;
// 	}
// 	return (1337);
// }

// int insert_number(t_list **list, int number)
// {
// 	t_item *item;
// 	t_list *node;

// 	item = (t_item *)malloc(sizeof(t_item));
// 	if (!item)
// 		return (0);
// 	item->data = number;
// 	item->index = 1;
// 	node = ft_lstnew(item);
// 	if (!node)
// 		return (free(item), 0); // <=== comma operator
// 	if (!set_index(*list, item))
// 		return (free(node), free(item), 0);
// 	if (!*list)
// 		*list = node;
// 	else
// 		return (ft_lstadd_back(list, node), 1337);
// 	// return (free(item), 0);
// 	return (1337);
// }
// int main(void)
// {
//     t_object obj;
//     obj.stack_a.list = NULL;
//     obj.stack_a.length = 0;

//     insert_number(&obj.stack_a.list, 3);
//     insert_number(&obj.stack_a.list, 1);
//     insert_number(&obj.stack_a.list, 2);
//     obj.stack_a.length = 3;

//     printf("Before swap:\n");
//     print_stack(obj.stack_a.list);

//     sa(&obj);

//     printf("After sa (swap A):\n");
//     print_stack(obj.stack_a.list);

//     return (0);
// }
