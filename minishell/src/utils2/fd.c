/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 23:32:21 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/19 23:32:29 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	safe_close(int *fd)
{
	if (fd && *fd >= 0)
	{
		close(*fd);
		*fd = -1;
	}
}

int	redirect_fd(int from, int to)
{
	if (from == to)
		return (0);
	if (dup2(from, to) < 0)
	{
		perror("dup2");
		return (-1);
	}
	return (0);
}
