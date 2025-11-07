/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 10:11:05 by haallaou          #+#    #+#             */
/*   Updated: 2025/06/27 17:11:23 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char *s1, char *s2)
{
	char	*str;
	size_t	s1len;
	size_t	s2len;

	if (!s1)
		s1len = 0;
	else
		s1len = ft_strlen(s1);
	s2len = ft_strlen(s2);
	str = (char *)malloc((s1len + s2len + 1) * sizeof(char));
	if (!str)
		return (NULL);
	ft_memcpy(str, s1, s1len);
	ft_memcpy(str + s1len, s2, s2len);
	str[s1len + s2len] = '\0';
	return (str);
}

// char	*ft_strjoin(char const *s1, char const *s2)
// {
// 	char	*str;
// 	size_t	s1len;
// 	size_t	s2len;

// 	if (!s1 || !s2)
// 		return (NULL);
// 	s1len = ft_strlen(s1);
// 	s2len = ft_strlen(s2);
// 	str = (char *)malloc((s1len + s2len + 1) * sizeof(char));
// 	if (!str)
// 		return (NULL);
// 	ft_memcpy(str, s1, s1len);
// 	ft_memcpy(str + s1len, s2, s2len);
// 	str[s1len + s2len] = '\0';
// 	return (str);
// }
// int main()
// {
// 	char btata[] = "hello";
// 	char koko[] = "world";

// 	printf("%s", ft_strjoin(btata, koko));
// }