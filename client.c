/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjahkola <jjahkola@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 14:32:29 by jjahkola          #+#    #+#             */
/*   Updated: 2025/08/17 13:31:50 by jjahkola         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static volatile sig_atomic_t	g_sig_received;

void	handle_sig_confirmation(int signum)
{
	if (signum == SIGUSR1)
		g_sig_received = 1;
	if (signum == SIGUSR2)
	{
		ft_printf("Message sent successfully, terminating client.\n");
		exit(EXIT_SUCCESS);
	}
}

void	send_len(pid_t server, size_t len)
{
	int	i;
	int	bit;

	i = 31;
	while (i >= 0)
	{
		bit = (len >> i) & 1;
		if (bit == 1)
			kill(server, SIGUSR1);
		if (bit == 0)
			kill(server, SIGUSR2);
		i--;
		while (!g_sig_received)
			usleep(50);
		g_sig_received = 0;
	}
}

void	send_char(pid_t server, unsigned char c)
{
	int	i;
	int	bit;

	i = 7;
	while (i >= 0)
	{
		bit = (c >> i) & 1;
		if (bit == 1)
			kill(server, SIGUSR1);
		if (bit == 0)
			kill(server, SIGUSR2);
		i--;
		while (!g_sig_received)
			usleep(50);
		g_sig_received = 0;
	}
}

void	send_string(pid_t server, char *string, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		send_char(server, string[i]);
		i++;
	}
}

int	main(int argc, char **argv)
{
	pid_t	server;
	char	*input_string;
	size_t	len;

	if (!valid_args(argc))
		return (EXIT_FAILURE);
	if (!valid_pid(argv[1]))
		return (EXIT_FAILURE);
	if (!valid_msg(argv[2]))
		return (EXIT_FAILURE);
	server = (pid_t)ft_atoi(argv[1]);
	input_string = argv[2];
	len = ft_strlen(input_string);
	signal(SIGUSR1, handle_sig_confirmation);
	signal(SIGUSR2, handle_sig_confirmation);
	send_len(server, len);
	send_string(server, input_string, len);
	while (9000)
		pause();
	return (EXIT_SUCCESS);
}
