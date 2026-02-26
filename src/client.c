/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: blamotte <blamotte@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 16:26:17 by blamotte          #+#    #+#             */
/*   Updated: 2026/02/11 16:40:18 by blamotte         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile int	g_received = 0;

void	is_received(int signal)
{
	(void)signal;
	g_received = 1;
}

void	char_to_signal(int pid, char c)
{
	int	i;

	i = 7;
	while (i >= 0)
	{
		g_received = 0;
		if ((c >> i) & 1)
		{
			if (kill(pid, SIGUSR2) == -1)
				exit(1);
		}
		else if (kill(pid, SIGUSR1) == -1)
			exit(1);
		while (!g_received)
			pause();
		i--;
	}
}

int	main(int ac, char **av)
{
	struct sigaction	sa;
	int					pid;

	if (ac == 3)
	{
		pid = ft_atoi(av[1]);
		if (pid <= 0)
			return (write(1, "Invalid PID\n", 12), 1);
		sa.sa_handler = is_received;
		sa.sa_flags = 0;
		sigemptyset(&sa.sa_mask);
		if (sigaction(SIGUSR1, &sa, NULL) == -1)
			exit(1);
		if (sigaction(SIGUSR2, &sa, NULL) == -1)
			exit(1);
		while (*av[2])
			char_to_signal(pid, (char)*(av[2]++));
		char_to_signal(pid, '\0');
		return (0);
	}
	return (1);
}
