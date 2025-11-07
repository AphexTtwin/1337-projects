/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/05 16:48:32 by haallaou          #+#    #+#             */
/*   Updated: 2025/01/12 21:39:19 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

void	ft_putchar(char c, int *len);
void	ft_putstr(char *s, int *len);
void	print_num(unsigned int nb, int *len);
void	print_ptr(void *p, int *len);
void	ft_print_fortmat(int format, va_list ptr, int *len);
void	hex_upper(unsigned int n, int *len);
void	hex_lower(unsigned long n, int *len);
void	ft_putnbr(int n, int *len);

int		ft_get_format(char text);
int		ft_printf(const char *fmt, ...);

#endif