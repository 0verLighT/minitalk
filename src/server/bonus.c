/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 21:37:23 by amartel           #+#    #+#             */
/*   Updated: 2025/12/13 21:48:08 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

# ifndef _POSIX_C_SOURCE
#  define _POSIX_C_SOURCE 199309L
# endif
#include "minitalk.h"

static void	putnbr(pid_t n, int fd)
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
char	*ft_strjoin(char *s1, char s2)
{
	char	*new_str;
	size_t	i;

	if (!s1 || !s2)
		return (NULL);
	new_str = malloc(sizeof(char) * (ft_strlen(s1) + 1 + 1));
	if (!new_str)
		return (NULL);
	i = 0;
	while (*s1)
		new_str[i++] = *s1++;
	new_str[i++] = s2;
	return (new_str);
}

void	display(int sig, siginfo_t *info, void *context)
{
	static int				i = 0;
	static unsigned char	c = 0;
	static char 			*s = "";
	
	(void)context;
	if (sig == SIGUSR2)
		c |= (1 << (7 - i));
	++i;
	if (i == 8)
	{
		s = ft_strjoin(s, c);
		i = 0;
		c = 0;
	}
	if (c == '\0')
	{
		write(1, s, ft_strlen(s));
		kill(info->si_pid, SIGUSR2);
		s = "";
	}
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