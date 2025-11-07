/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 16:00:44 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/13 18:05:13 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "../libs/libft/libft.h"
# include <limits.h>
# include <stdarg.h>

typedef struct s_item
{
	int		data;
	int		index;
}			t_item;

typedef struct s_stack
{
	t_list	*list;
	int		length;
}			t_stack;

typedef struct s_object
{
	t_stack	stack_a;
	t_stack	stack_b;
	int		max;
}			t_object;

/*		Parsing				*/
int			stack_init(t_object *obj, char **strs);

/*		Instructions		*/
void		pa(t_object *obj);
void		pb(t_object *obj);
void		sa(t_object *obj);
void		sb(t_object *obj);
void		ss(t_object *obj);
void		ra(t_object *obj);
void		rb(t_object *obj);
void		rr(t_object *obj);
void		rra(t_object *obj);
void		rrb(t_object *obj);
void		rrr(t_object *obj);

/*        Sort                */
int			initial_or_second_part(t_stack stack, int target);
int			is_sorted(t_list *lst);
void		sort(t_object *obj);

/*        Stack Utilities        */
int			get_item_index(t_list *node);
int			get_first_index(t_stack stack);
int			get_last_index(t_stack stack);

/*      mini_printf          */
void		ft_printf(const char *format, ...);

#endif