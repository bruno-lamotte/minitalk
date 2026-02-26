/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blamotte <blamotte@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:26:30 by blamotte          #+#    #+#             */
/*   Updated: 2026/02/11 16:37:09 by blamotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	signal_to_char(int signal, siginfo_t *info, void *context)
{
	static char	c = 0;
	static int	i;
	static int	client_pid;

	(void)context;
	if (client_pid != info->si_pid)
	{
		i = 7;
		c = 0;
		client_pid = info->si_pid;
	}
	if (signal == SIGUSR2)
		c |= (1 << i);
	i--;
	if (i < 0)
	{
		write(1, &c, 1);
		i = 7;
		c = 0;
	}
	if (kill(client_pid, SIGUSR1) == -1)
		exit(1);
}

int	main(void)
{
	struct sigaction	sa;

	write(1, "Server PID: ", 11);
	ft_putnbr_fd(getpid(), 1);
	write(1, "\n", 1);
	sa.sa_sigaction = signal_to_char;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		exit(1);
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		exit(1);
	while (1)
		pause();
	return (0);
}
