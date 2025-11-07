/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 23:28:24 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:29:07 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "gc.h"

static void	*gc_memmove(void *dest, const void *src, size_t n)
{
	unsigned char		*dst;
	const unsigned char	*surc;

	dst = (unsigned char *)dest;
	surc = (const unsigned char *)src;
	if (!dst && !surc)
		return (0);
	if (dst == surc || n == 0)
		return (dest);
	if (dst < surc)
	{
		while (n--)
			*dst++ = *surc++;
	}
	else
	{
		dst += n;
		surc += n;
		while (n--)
			*--dst = *--surc;
	}
	return ((void *)dest);
}

size_t	gc_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*gc_substr(char const *s, unsigned int start, size_t len, t_gc *gc)
{
	char	*str;
	size_t	s_len;

	if (!s)
		return (NULL);
	s_len = gc_strlen(s);
	if (!s)
		return (NULL);
	if (start >= s_len)
		return (gc_strdup(gc, ""));
	if (len > s_len - start)
		len = s_len - start;
	str = (char *)gc_malloc(gc, len * sizeof(char) + 1);
	if (!str)
		return (NULL);
	gc_memmove(str, s + start, len);
	str[len] = '\0';
	return (str);
}
