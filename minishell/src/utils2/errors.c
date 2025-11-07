/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:33:03 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/19 23:33:12 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	perror_fn(const char *ctx, const char *name)
{
	if (ctx)
	{
		ft_putstr_fd((char *)ctx, 2);
		ft_putstr_fd(": ", 2);
	}
	if (name)
	{
		ft_putstr_fd((char *)name, 2);
		ft_putstr_fd(": ", 2);
	}
	perror(NULL);
}
