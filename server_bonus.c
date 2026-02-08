/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egokce <egokce@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/26 02:46:23 by egokce            #+#    #+#             */
/*   Updated: 2025/02/14 19:25:47 by egokce           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "./ft_printf/ft_printf.h"

static void	ft_error(void)
{
	ft_printf("error\n");
	exit(EXIT_FAILURE);
}

static void	ft_sig_handler(int sig, siginfo_t *info, void *context)
{
	static int	i = 0;
	static char	c = 0;

	(void) context;
	if (sig == SIGUSR1)
		c = ((c << 1) | 1);
	else
		c = c << 1;
	i++;
	if (i == 8)
	{
		if (c == '\0')
		{
			if (kill((info->si_pid), SIGUSR1) == -1)
				ft_error();
		}
		else
			if (write(1, &c, 1) == -1)
				ft_error();
		c = 0;
		i = 0;
	}
	if (kill((info->si_pid), SIGUSR2))
		ft_error();
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = ft_sig_handler;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	ft_printf("server pid: %d\n", getpid());
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		ft_error();
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		ft_error();
	while (1)
		pause();
}
