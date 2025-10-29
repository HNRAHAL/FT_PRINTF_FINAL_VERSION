/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   percent_case.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrahal <hrahal@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 12:02:29 by hrahal            #+#    #+#             */
/*   Updated: 2025/10/26 14:08:55 by hrahal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	percent_case(t_format *flg, int w_nbr)
{
	int	count;

	count = 0;
	if (w_nbr == -1)
		count += b_ft_putchar('%');
	else
	{
		if (flg->minus_flag)
		{
			count += b_ft_putchar('%');
			while ((--(w_nbr)) > 0)
				count += b_ft_putchar(' ');
		}
		else
		{
			while (--(w_nbr) > 0)
				count += b_ft_putchar(' ');
			count += b_ft_putchar('%');
		}
	}
	return (count);
}
