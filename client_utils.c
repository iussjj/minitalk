/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jjahkola <jjahkola@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/17 10:42:43 by jjahkola          #+#    #+#             */
/*   Updated: 2025/08/17 13:23:01 by jjahkola         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

int	valid_args(int argc)
{
	if (argc != 3)
	{
		ft_printf("Error: invalid inputs!\n");
		ft_printf("Please execute with PID and message.");
		return (FALSE);
	}
	return (TRUE);
}

int	valid_pid(char *pid_string)
{
	int	i;

	i = 0;
	if (pid_string[0] == '\0')
		return (ft_printf("Error: invalid PID format!\n"), FALSE);
	while (pid_string[i] != '\0')
	{
		if (!ft_isdigit(pid_string[i]))
			return (ft_printf("Error: invalid PID format!\n"), FALSE);
		i++;
	}
	if (kill((pid_t)ft_atoi(pid_string), 0) == INVALID)
		return (ft_printf("Error: PID does not exist!\n"), FALSE);
	return (TRUE);
}

int	valid_msg(char *msg_string)
{
	if (ft_strlen(msg_string) == 0)
		return (ft_printf("Error: message string empty!\n"), FALSE);
	return (TRUE);
}
