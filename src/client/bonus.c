/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 21:36:31 by amartel           #+#    #+#             */
/*   Updated: 2025/12/13 23:45:18 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "minitalk.h"

volatile sig_atomic_t g_server_ready = 0;

void sig_server(int sig)
{
	if (sig == SIGUSR1)
		g_server_ready = 1;
	else if (sig == SIGUSR2)
		write(1, "The message was send to the server !\n", 38);
}

void	convert_bin(char *s, pid_t server)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 8;
	signal(SIGUSR1, sig_server);
	signal(SIGUSR2, sig_server);
	while (s[i])
	{
		while (j-- > 0)
		{
			g_server_ready = 0;
			if (s[i] & (1 << j))
				kill(server, SIGUSR2);
			else
				kill(server, SIGUSR1);
			while (g_server_ready == 0)
				pause();
		}
		j = 8;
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
	convert_bin("\n\0", server);
	return (0);
}