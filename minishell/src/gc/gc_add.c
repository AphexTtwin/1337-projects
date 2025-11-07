/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_add.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:27:18 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/28 01:44:45 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

static int	gc_grow(t_gc *gc)
{
	size_t	new_cap;
	void	**new_items;
	size_t	i;

	if (gc->cap == 0)
		new_cap = 16;
	else
		new_cap = gc->cap * 2;
	new_items = (void **)malloc(new_cap * sizeof(void *));
	if (!new_items)
		return (0);
	i = 0;
	while (i < gc->count)
	{
		new_items[i] = gc->items[i];
		i++;
	}
	free(gc->items);
	gc->items = new_items;
	gc->cap = new_cap;
	return (1);
}

/* Add ptr to GC's tracking. If ptr is NULL, success. If ptr already tracked,
	success.
 * Return 1 on success, 0 on allocation failure.
 */
int	gc_add(t_gc *gc, void *ptr)
{
	size_t	i;

	if (!ptr)
		return (1);
	i = 0;
	while (i < gc->count)
	{
		if (gc->items[i] == ptr)
			return (1);
		i++;
	}
	if (gc->count == gc->cap && gc_grow(gc) == 0)
		return (0);
	gc->items[gc->count++] = ptr;
	return (1);
}
