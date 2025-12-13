/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: amartel <amartel@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/13 01:21:55 by amartel           #+#    #+#             */
/*   Updated: 2025/12/13 01:24:34 by amartel          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H
# ifndef _POSIX_C_SOURCE
# define _POSIX_C_SOURCE 199309L
#endif

#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <signal.h>
#include <stdio.h>

size_t	ft_strlen(char *s);
int		ft_atoi_base(const char *nptr, const char *base);

#endif
