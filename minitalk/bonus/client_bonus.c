/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: haallaou <haallaou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/27 18:34:41 by haallaou          #+#    #+#             */
/*   Updated: 2025/03/31 01:39:59 by haallaou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static volatile sig_atomic_t	g_ack = 0;

static void	ack_handler(int sig)
{
	if (sig == SIGUSR2)
		write(1, "Message sent successfully\n", 26);
	else
		g_ack = 1;
}

static void	send_signal(int pid, int signal)
{
	int	retries;
	int	ack_retries;

	retries = 500;
	while (retries--)
	{
		g_ack = 0;
		if (kill(pid, signal) == -1)
			exit(write(2, "Error: Failed to send signal\n", 29));
		ack_retries = 100;
		while (!g_ack && ack_retries--)
			usleep(1000);
		if (g_ack)
			return ;
	}
	exit(write(2, "Error: Server unresponsive\n", 27));
}

void	send_char(int pid, char c)
{
	int	i;
	int	signal_to_send;

	i = 8;
	while (i--)
	{
		if ((c >> i) & 1)
			signal_to_send = SIGUSR2;
		else
			signal_to_send = SIGUSR1;
		send_signal(pid, signal_to_send);
	}
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	int					pid;
	int					i;

	if (ac != 3)
		return (write(2, "Usage: ./client <PID> <MESSAGE>\n", 32), 0);
	pid = ft_atoi(av[1]);
	if (pid <= 0)
		return (write(2, "Error: Invalid PID\n", 19), 0);
	sa.sa_handler = ack_handler;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		return (write(2, "Error: Signal setup failed\n", 27), 0);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		return (write(2, "Error: Signal setup failed\n", 27), 0);
	i = 0;
	while (av[2][i])
		send_char(pid, av[2][i++]);
	send_char(pid, '\0');
	return (0);
}
