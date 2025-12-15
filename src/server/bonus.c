/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 21:37:23 by amartel           #+#    #+#             */
/*   Updated: 2025/12/14 20:50:38 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef _POSIX_C_SOURCE
# define _POSIX_C_SOURCE 199309L
#endif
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
	size_t	len;

	if (!s1)
		len = 0;
	else
		len = ft_strlen(s1);
	new_str = malloc(sizeof(char) * (len + 2));
	if (!new_str)
		return (NULL);
	i = 0;
	if (s1)
	{
		while (s1[i])
		{
			new_str[i] = s1[i];
			i++;
		}
	}
	new_str[i] = s2;
	new_str[i + 1] = '\0';
	return (new_str);
}

static char	*print_or_strjoin(char c, char *s, siginfo_t *info)
{
	char	*temp;

	if (c == '\0')
	{
		write(1, s, ft_strlen(s));
		write(1, "\n", 1);
		free(s);
		s = NULL;
		kill(info->si_pid, SIGUSR2);
	}
	else
	{
		temp = s;
		s = ft_strjoin(s, c);
		free(temp);
	}
	return (s);
}

void	display(int sig, siginfo_t *info, void *context)
{
	static int				i = 0;
	static unsigned char	c = 0;
	static char				*s = NULL;

	(void)context;
	if (!s)
		s = ft_strdup("");
	if (sig == SIGUSR2)
		c |= (1 << (7 - i));
	++i;
	if (i == 8)
	{
		s = print_or_strjoin(c, s, info);
		i = 0;
		c = 0;
	}
	kill(info->si_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;
	pid_t				id;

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
