/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_alloc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:27:57 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:27:59 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

static size_t	ms_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s && s[i])
		i++;
	return (i);
}

static char	*ms_strcpy(char *dst, const char *src)
{
	size_t	i;

	i = 0;
	while (src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}

void	*gc_malloc(t_gc *gc, size_t size)
{
	void	*p;

	p = malloc(size);
	if (!p)
		return (NULL);
	if (gc_add(gc, p) == 0)
	{
		free(p);
		return (NULL);
	}
	return (p);
}

char	*gc_strdup(t_gc *gc, const char *s)
{
	size_t	len;
	char	*dup;

	if (!s)
		return (NULL);
	len = ms_strlen(s);
	dup = (char *)gc_malloc(gc, len + 1);
	if (!dup)
		return (NULL);
	return (ms_strcpy(dup, s));
}
