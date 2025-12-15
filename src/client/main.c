/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:11:53 by amartel           #+#    #+#             */
/*   Updated: 2025/12/14 21:07:43 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

volatile sig_atomic_t	g_server_ready = 0;

static void	sig_server(int sig)
{
	(void)sig;
	g_server_ready = 1;
}

static void	send_char(unsigned char c, pid_t server)
{
	size_t	j;

	j = 8;
	while (j-- > 0)
	{
		g_server_ready = 0;
		if ((c >> j) & 1)
			kill(server, SIGUSR2);
		else
			kill(server, SIGUSR1);
		while (g_server_ready == 0)
			pause();
	}
}

static void	convert_bin(char *s, pid_t server)
{
	size_t	i;

	i = 0;
	signal(SIGUSR1, sig_server);
	while (s[i])
	{
		send_char(s[i], server);
		++i;
	}
}

static int	ft_isdigit(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] >= '0' && s[i] <= '9')
			++i;
		else
			return (1);
	}
	return (0);
}

int	main(int ac, char **av)
{
	pid_t	server;

	if (ac != 3)
	{
		write(1, "./client <PID_SERVER> <string to send>\n", 40);
		return (-1);
	}
	if (ft_isdigit(av[1]) == 1 || ft_atoi_base(av[1], "0123456789") <= 0)
	{
		write(1, "pid Error\n", 11);
		return (-1);
	}
	server = ft_atoi_base(av[1], "0123456789");
	convert_bin(av[2], server);
	send_char('\0', server);
	return (0);
}
