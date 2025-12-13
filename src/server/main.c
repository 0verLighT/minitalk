/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/12 15:11:55 by amartel           #+#    #+#             */
/*   Updated: 2025/12/13 01:25:13 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

void	putnbr(pid_t n, int fd)
{
	char	digit;

	if (n > 9)
	{
		putnbr(n / 10, 1);
		putnbr(n % 10, 1);
	}
	else
	{
		digit = n + '0';
		write(fd, &digit, 1);
	}
}
void	display(int sig, siginfo_t *info, void *context)
{
	static int	i;

	i = 0;
	(void)context;
	(void)i;
	if (sig == SIGUSR1)
		write(1, "0", 1);
	else
		write(1, "1", 1);
	kill(info->si_pid, SIGUSR1);
}
int	main(void)
{
	struct sigaction	sa;
	pid_t	id;

	id = getpid();
	putnbr(id, 1);
	write(1, "\n", 1);
	sa.sa_sigaction = display;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
}