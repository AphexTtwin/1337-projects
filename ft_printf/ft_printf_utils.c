/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/11/01 00:30:39 by oaboulgh          #+#    #+#             */
/*   Updated: 2025/01/12 21:49:48 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putchar(char c, int *len)
{
	if (write(1, &c, 1))
	{
		*len += 1;
		return ;
	}
	*len = -1;
}

void	ft_putstr(char *s, int *len)
{
	if (!s)
	{
		write(1, "(null)", 6);
		*len += 6;
		return ;
	}
	while (*s)
	{
		ft_putchar(*s, len);
		s++;
	}
}

void	print_num(unsigned int nb, int *len)
{
	if (nb > 9)
	{
		ft_putnbr(nb / 10, len);
		ft_putnbr(nb % 10, len);
	}
	else
		ft_putchar(nb + '0', len);
}

void	ft_putnbr(int n, int *len)
{
	char	c;

	if (n == -2147483648)
	{
		ft_putstr("-2147483648", len);
		return ;
	}
	if (n >= 0 && n <= 9 && *len != -1)
	{
		c = n + '0';
		write(1, &c, 1);
		(*len)++;
	}
	else if (n < 0)
	{
		write(1, "-", 1);
		(*len)++;
		print_num(-n, len);
	}
	else if (n > 0)
	{
		print_num(n / 10, len);
		print_num(n % 10, len);
	}
}

void	print_ptr(void *p, int *len)
{
	if (p == NULL)
	{
		ft_putstr("(nil)", len);
		return ;
	}
	ft_putchar('0', len);
	ft_putchar('x', len);
	hex_lower((unsigned long)p, len);
}
