/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:28:18 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:28:55 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

static void	*gc_memcpy(void *dest, const void *src, size_t n)
{
	size_t	i;

	if (!dest && !src)
		return (NULL);
	i = 0;
	while (i < n)
	{
		((unsigned char *)dest)[i] = ((unsigned char *)src)[i];
		i++;
	}
	return ((void *)dest);
}

char	*gc_strjoin(t_gc *gc, char *s1, char *s2)
{
	char	*str;
	size_t	s1len;
	size_t	s2len;

	if (!s1)
		s1len = 0;
	else
		s1len = gc_strlen(s1);
	s2len = gc_strlen(s2);
	str = (char *)gc_malloc(gc, (s1len + s2len + 1) * sizeof(char));
	if (!str)
		return (NULL);
	gc_memcpy(str, s1, s1len);
	gc_memcpy(str + s1len, s2, s2len);
	str[s1len + s2len] = '\0';
	return (str);
}
