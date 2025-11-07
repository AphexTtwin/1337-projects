/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 01:35:53 by haallaou          #+#    #+#             */
/*   Updated: 2025/03/28 18:17:41 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# include <signal.h>
# include <stdarg.h>
# include <stdlib.h>
# include <unistd.h>

void	send_char(int pid, char c);
void	handler(int signum, siginfo_t *info, void *context);
int		ft_printf(const char *format, ...);
int		ft_atoi(const char *str);

#endif