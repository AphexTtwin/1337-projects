/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/29 16:04:58 by haallaou          #+#    #+#             */
/*   Updated: 2025/04/14 18:48:29 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

// static void print_stack(t_list *list)
// {
//     while (list)
//     {
//         t_item *item = (t_item *)list->content;
//         printf("%d ", item->data);
//         list = list->next;
//     }
//     printf("\n");
// }
// print_stack(obj.stack_a.list);

void	ft_putchar(char c)
{
	write(1, &c, 1);
}

void	ft_putstr(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		ft_putchar(str[i]);
		i++;
	}
}

void	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	char	*str;

	va_start(args, format);
	i = 0;
	while (format[i])
	{
		if (format[i] == '%' && format[i + 1] == 's')
		{
			str = va_arg(args, char *);
			if (str)
				ft_putstr(str);
			i += 2;
		}
		else
		{
			ft_putchar(format[i]);
			i++;
		}
	}
	va_end(args);
}

int	main(int ac, char **av)
{
	t_object	obj;

	if (ac < 2)
		return (0);
	ft_memset(&obj, 0, sizeof(obj));
	if (!stack_init(&obj, av + 1))
	{
		ft_putstr_fd("Error\n", 2);
		return (1);
	}
	sort(&obj);
	ft_lstclear(&obj.stack_a.list, free);
	return (0);
}
