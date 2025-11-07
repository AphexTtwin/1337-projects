/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 01:30:48 by haallaou          #+#    #+#             */
/*   Updated: 2025/03/30 21:29:20 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static pid_t	g_pid = 0;

static void	init(char *sim, int *dim, int *global)
{
	*sim = 0;
	*dim = 0;
	*global = 0;
}

static void	init2(char *sim, int *dim)
{
	*sim = 0;
	*dim = 0;
}

void	handler(int signum, siginfo_t *info, void *context)
{
	static char	c;
	static int	i;
	pid_t		cpid;

	(void)context;
	if (g_pid == 0)
		g_pid = info->si_pid;
	cpid = info->si_pid;
	if (cpid != g_pid)
		init(&c, &i, &g_pid);
	c = (c << 1) | (signum == SIGUSR2);
	i++;
	if (i == 8)
	{
		if (!c)
			write(1, "\n", 1);
		else
			write(1, &c, 1);
		init2(&c, &i);
	}
	if (kill(info->si_pid, SIGUSR1) == -1)
		write(2, "Error: Failed to send ACK\n", 26);
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		||sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		write(2, "Error: Failed to set up signal\n", 31);
		return (1);
	}
	ft_printf("Server PID: %d\n", getpid());
	while (1)
		pause();
	return (0);
}
