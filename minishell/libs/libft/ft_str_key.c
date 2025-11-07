/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_str_key.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/05 22:09:05 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:34:57 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

/*
** Extracts the portion of the string before the first '=' character.
** Returns a newly allocated string containing everything before the first '=',
** or a duplicate of the original string if no '=' is found.
** Returns NULL if the input string is NULL.
*/

char	*ft_str_key(char *str)
{
	char	*result;
	size_t	len;
	char	*equal_ptr;

	if (!str)
		return (NULL);
	equal_ptr = ft_strchr(str, '=');
	if (equal_ptr == NULL)
		return (ft_strdup(str));
	len = equal_ptr - str;
	result = (char *)malloc(sizeof(char) * (len + 1));
	if (!result)
		return (NULL);
	ft_strlcpy(result, str, len + 1);
	return (result);
}

// #include <stdio.h>
// int main()
// {
// 	char *lobo = ft_str_key("hey=gogo");
// 	printf("%s\n", lobo);
// }
