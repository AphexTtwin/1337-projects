/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 14:18:08 by haallaou          #+#    #+#             */
/*   Updated: 2025/01/13 15:23:18 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	hex_upper(unsigned int n, int *len)
{
	if (n <= 15 && *len != -1)
		ft_putchar("0123456789ABCDEF"[n], len);
	else if (n > 15)
	{
		hex_upper(n / 16, len);
		hex_upper(n % 16, len);
	}
}

void	hex_lower(unsigned long n, int *len)
{
	if (n <= 15 && *len != -1)
		ft_putchar("0123456789abcdef"[n], len);
	else if (n > 15)
	{
		hex_lower(n / 16, len);
		hex_lower(n % 16, len);
	}
}

int	ft_get_format(char text)
{
	if (text == 'd' || text == 'i')
		return (1);
	else if (text == 'x')
		return (2);
	else if (text == 'X')
		return (3);
	else if (text == 'p')
		return (4);
	else if (text == 's')
		return (5);
	else if (text == 'c')
		return (6);
	else if (text == 'u')
		return (7);
	else if (text == '%')
		return (8);
	return (0);
}

void	ft_print_fortmat(int format, va_list ptr, int *len)
{
	if ((format <= 0) || (format > 8))
		return ;
	if (format == 5)
		ft_putstr(va_arg(ptr, char *), len);
	else if (format == 1)
		ft_putnbr(va_arg(ptr, int), len);
	else if (format == 2)
		hex_lower(va_arg(ptr, unsigned int), len);
	else if (format == 3)
		hex_upper(va_arg(ptr, unsigned int), len);
	else if (format == 4)
		print_ptr(va_arg(ptr, void *), len);
	else if (format == 6)
		ft_putchar(va_arg(ptr, int), len);
	else if (format == 7)
		print_num(va_arg(ptr, unsigned int), len);
	else if (format == 8)
		ft_putchar('%', len);
	else if (format == 0)
		return ;
}

int	ft_printf(const char *fmt, ...)
{
	va_list	args;
	int		len;

	len = 0;
	if (!fmt)
		return (-1);
	va_start(args, fmt);
	while (*fmt)
	{
		while (*fmt != '%' && *fmt)
		{
			ft_putchar(*fmt, &len);
			fmt++;
		}
		if (*fmt && ft_get_format(*(fmt + 1)) > 0)
		{
			ft_print_fortmat(ft_get_format(*(fmt + 1)), args, &len);
			fmt++;
		}
		if (!(*fmt))
			break ;
		fmt++;
	}
	va_end(args);
	return (len);
}
// #include <stdio.h>

// int	main(void)
// {
// 	int count = 0;
// 	int lolo = 0;
// 	// ft_printf("Char: %c\n", 'A');
// 	// ft_printf("String: %s\n", "sky");
// 	// ft_printf("Pointer: %p\n", &ft_printf);
// 	// printf("Pointer: [%p]\n", &ft_printf);
// 	// count = ft_printf("Number: %d\n", 42);
// 	// ft_printf("Unsigned: %u\n",4294967295);
// 	// ft_printf("Hex: %x\n", 255);
// 	// ft_printf("Percent: %%\n");
// 	// ft_printf("Negative Number: %d\n", -42);
// 	// printf("%d\n", count);
// 	// ft_printf("%%\n");
// 	// printf("%%\n");
// // // 	printf("%d\n", INT_MAX);
// // // 	printf("%lld\n", (long long int)INT_MAX); // LONG LONG INT
// // // printf("%d\n", i);
// // // printf("%d\n", c);
// 	return (0);
// }