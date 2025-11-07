/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 21:12:48 by haallaou          #+#    #+#             */
/*   Updated: 2025/08/27 23:30:09 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

/* SIGINT handler used in interactive parent (when at prompt). */
static void	handle_sigint(int signo)
{
	(void)signo;
	write(STDOUT_FILENO, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
	set_exit_status(130);
}

/* Install handlers for interactive parent (readline prompt). */
void	setup_signals_interactive(void)
{
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}

/* For child processes: restore default terminal behavior so they respond
   to Ctrl-C, Ctrl-\, and Ctrl-Z normally. */
void	setup_signals_child(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

/* While parent launches/waits children, ignore terminal signals so the
   parent does not also react to Ctrl-C/Ctrl-\ and print the prompt
   while a foreground child is running. */
void	setup_signals_parent_wait(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}
