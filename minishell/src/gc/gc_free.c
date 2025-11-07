/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:28:00 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:28:02 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

void	gc_free_all(t_gc *gc)
{
	size_t	i;

	i = 0;
	while (i < gc->count)
	{
		free(gc->items[i]);
		i++;
	}
	free(gc->items);
	gc->items = NULL;
	gc->count = 0;
	gc->cap = 0;
}

int	gc_remove(t_gc *gc, void *ptr)
{
	size_t	i;

	i = 0;
	while (i < gc->count)
	{
		if (gc->items[i] == ptr)
		{
			gc->items[i] = gc->items[gc->count - 1];
			gc->count--;
			return (1);
		}
		i++;
	}
	return (0);
}
