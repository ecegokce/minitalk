/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egokce <egokce@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/26 02:46:21 by egokce            #+#    #+#             */
/*   Updated: 2025/02/14 19:21:08 by egokce           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>
#include "./ft_printf/ft_printf.h"

volatile int	g_control = 0;

static void	ft_error(void)
{
	ft_printf("error\n");
	exit(EXIT_FAILURE);
}

static void	ft_send_bit(int pid, char c)
{
	int	i;

	i = 7;
	while (0 <= i)
	{
		g_control = 0;
		if (((c >> i) & 1) == 1)
		{
			if (kill(pid, SIGUSR1) == -1)
				ft_error();
		}
		else
			if (kill(pid, SIGUSR2) == -1)
				ft_error();
		while (!g_control)
			pause();
		i--;
	}
}

static void	ft_finish(int sig)
{
	if (sig == SIGUSR1)
		if (write(1, "message received\n", 17) == -1)
			ft_error();
	if (sig == SIGUSR2)
		g_control = 1;
}

static int	ft_str_to_pint(char *nptr)
{
	int	i;
	int	result;

	i = 0;
	result = 0;
	while ('0' <= nptr[i] && nptr[i] <= '9')
	{
		result = result * 10 + (nptr[i] - '0');
		i++;
	}
	return (result);
}

int	main(int ac, char **ag)
{
	int					pid;
	int					i;
	struct sigaction	sa;

	sa.sa_handler = ft_finish;
	sa.sa_flags = 0;
	sigemptyset(&sa.sa_mask);
	i = -1;
	if (sigaction(SIGUSR2, &sa, NULL) == -1)
		ft_error();
	if (sigaction(SIGUSR1, &sa, NULL) == -1)
		ft_error();
	if (ac == 3)
	{
		pid = ft_str_to_pint(ag[1]);
		if (pid < 2)
			ft_error();
		while (ag[2][++i])
			ft_send_bit(pid, ag[2][i]);
	}
	else
		ft_error();
	ft_send_bit(pid, '\0');
	return (0);
}
