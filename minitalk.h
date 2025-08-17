/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minitalk.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjahkola <jjahkola@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/15 13:40:50 by jjahkola          #+#    #+#             */
/*   Updated: 2025/08/17 13:26:30 by jjahkola         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINITALK_H
# define MINITALK_H

# define _GNU_SOURCE
# include <signal.h>
# include "libft/libft.h"

# define TRUE 1
# define FALSE 0
# define VALID 0
# define INVALID -1

typedef struct s_server_status
{
	volatile sig_atomic_t	bits_received;
	volatile sig_atomic_t	receive_chars;
	size_t					len;
	char					*msg;
}	t_server_status;

//client_utils.c

int	valid_args(int argc);
int	valid_pid(char *pid_string);
int	valid_msg(char *msg_string);

#endif
