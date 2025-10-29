/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus_helper.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrahal <hrahal@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/29 21:13:47 by hrahal            #+#    #+#             */
/*   Updated: 2025/10/29 21:16:36 by hrahal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	else_case(const char *fmt, t_conv *cv)
{
	int	count;

	count = 0;
	count += write(1, &fmt[cv->i], 1);
	if (count == -1)
		return (-1);
	(cv->i)++;
	return (count);
}

void	return_width(const char *fmt, t_conv *cv)
{
	if (fmt[cv->i] >= '0' && fmt[cv->i] <= '9')
	{
		cv->w_nbr = 0;
		while (fmt[cv->i] >= '0' && fmt[cv->i] <= '9')
			cv->w_nbr = (cv->w_nbr * 10 + (fmt[(cv->i)++] - '0'));
	}
}

void	return_prescion(const char *fmt, t_conv *cv)
{
	if (fmt[cv->i] == '.')
	{
		(cv->i)++;
		cv->p_nbr = 0;
		while (fmt[cv->i] >= '0' && fmt[cv->i] <= '9')
			cv->p_nbr = (cv->p_nbr * 10 + (fmt[(cv->i)++] - '0'));
	}
}
