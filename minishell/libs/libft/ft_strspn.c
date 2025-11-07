/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strspn.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 15:58:23 by haallaou          #+#    #+#             */
/*   Updated: 2025/03/29 15:58:24 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

size_t	ft_strspn(char *s, char *reject)
{
	size_t	count;
	size_t	i;

	count = 0;
	i = 0;
	while (*s)
	{
		while (reject[i] && *s != reject[i])
			i++;
		if (reject[i] == '\0')
			return (count);
		i = 0;
		count++;
		s++;
	}
	return (count);
}

// int main()
// {
//     char *frtoto = "23456789092354456246245687653-+";
//     char *mo = "-+0123456789";

//     size_t j = ft_strlen(frtoto);

//     size_t  i = ft_strspn(frtoto, mo);
//     printf("%d\n", i);
//     printf("%d\n", j);

//     // i = 17;
// }
