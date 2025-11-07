/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/27 21:44:58 by haallaou          #+#    #+#             */
/*   Updated: 2025/06/27 21:57:30 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_strcmp(const char *s1, const char *s2)
{
	unsigned char	*ok;
	unsigned char	*bro;

	ok = (unsigned char *)s1;
	bro = (unsigned char *)s2;
	while (ok && bro)
	{
		if (*ok != *bro)
			return (*ok - *bro);
		if (*ok == '\0')
			return (0);
		ok++;
		bro++;
	}
	return (0);
}
// #include <stdio.h>
// int main()
// {
// 	int i;
// 	printf("%d\n", i =ft_strcmp("cd ", "cd"));
// }