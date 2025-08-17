/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjahkola <jjahkola@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 14:32:34 by jjahkola          #+#    #+#             */
/*   Updated: 2025/08/17 13:26:12 by jjahkola         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static t_server_status	g_state;

void	reset_state(void)
{
	g_state.bits_received = 0;
	g_state.len = 0;
	g_state.receive_chars = FALSE;
	if (g_state.msg)
	{
		free(g_state.msg);
		g_state.msg = NULL;
	}
}

void	process_len(int signum)
{
	g_state.len <<= 1;
	if (signum == SIGUSR1)
		g_state.len |= 1;
	g_state.bits_received++;
}

void	process_msg(int signum)
{
	static size_t	c;
	static size_t	bit;

	if (g_state.bits_received <= 32)
	{
		c = 0;
		bit = 0;
	}
	if (bit == 8)
	{
		c++;
		bit = 0;
	}
	g_state.msg[c] <<= 1;
	if (signum == SIGUSR1)
		g_state.msg[c] |= 1;
	bit++;
	g_state.bits_received++;
}

void	handler(int signum, siginfo_t *info, void *context)
{
	(void)context;
	if (signum == SIGUSR1 || signum == SIGUSR2)
	{
		if (!g_state.receive_chars)
			process_len(signum);
		else
			process_msg(signum);
	}
	if (g_state.bits_received == 32)
	{
		g_state.receive_chars = TRUE;
		if (g_state.msg)
		{
			free(g_state.msg);
			g_state.msg = NULL;
		}
		g_state.msg = ft_calloc(g_state.len + 1, sizeof(char));
	}
	kill(info->si_pid, SIGUSR1);
	if ((size_t)g_state.bits_received == 32 + (g_state.len * 8))
	{
		ft_printf("%s\n", g_state.msg);
		kill(info->si_pid, SIGUSR2);
		reset_state();
	}
}

int	main(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = SA_SIGINFO;
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	ft_printf("Server PID is: %d\n", getpid());
	while (9000)
		pause();
	return (EXIT_SUCCESS);
}
