/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk_bonus.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 19:59:01 by haallaou          #+#    #+#             */
/*   Updated: 2025/03/31 02:21:15 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_BONUS_H
# define MINITALK_BONUS_H

# include <signal.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

void	send_char(int pid, char c);
void	handler(int signum, siginfo_t *info, void *context);
int		ft_printf(const char *format, ...);
int		ft_atoi(const char *str);

#endif