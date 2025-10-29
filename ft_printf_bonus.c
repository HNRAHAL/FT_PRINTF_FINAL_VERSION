/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hrahal <hrahal@student.42abudhabi.ae>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/26 11:50:12 by hrahal            #+#    #+#             */
/*   Updated: 2025/10/29 21:16:10 by hrahal           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

void	flag_check(const char *fmt, int *i, t_format *flag)
{
	flag->minus_flag = 0;
	flag->plus_flag = 0;
	flag->space_flag = 0;
	flag->hash_flag = 0;
	flag->zero_flag = 0;
	while (fmt[*i] == '0' || fmt[*i] == '-' || fmt[*i] == '+' || fmt[*i] == ' '
		|| fmt[*i] == '#')
	{
		if (fmt[*i] == '0')
			flag->zero_flag = 1;
		else if (fmt[*i] == '+')
			flag->plus_flag = 1;
		else if (fmt[*i] == ' ')
			flag->space_flag = 1;
		else if (fmt[*i] == '#')
			flag->hash_flag = 1;
		else if (fmt[*i] == '-')
			flag->minus_flag = 1;
		(*i)++;
	}
}

int	case_check(const char *fmt, t_format *flg, va_list *list, t_conv *cv)
{
	int	count;

	count = 0;
	if (fmt[cv->i] == 'c')
		count += character_case(list, flg, cv->w_nbr);
	else if (fmt[cv->i] == 's')
		count += string_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if ((fmt[cv->i] == 'd') || (fmt[cv->i] == 'i'))
		count += number_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if (fmt[cv->i] == 'u')
		count += u_number_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if (fmt[cv->i] == 'x')
		count += x_lower_number_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if (fmt[cv->i] == 'X')
		count += x_upper_number_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if (fmt[cv->i] == 'p')
		count += p_number_case(list, flg, cv->w_nbr, cv->p_nbr);
	else if (fmt[cv->i] == '%')
		count += percent_case(flg, cv->w_nbr);
	cv->i++;
	return (count);
}

int	main_case(va_list *list, const char *fmt, t_conv *cv, t_format *flg)
{
	int	count;

	count = 0;
	cv->i++;
	flag_check(fmt, &cv->i, flg);
	return_width(fmt, cv);
	return_prescion(fmt, cv);
	count += case_check(fmt, flg, list, cv);
	return (count);
}

int	ft_printf(const char *fmt, ...)
{
	va_list		list;
	t_format	flg;
	t_conv		cv;
	int			count;

	count = 0;
	cv.i = 0;
	va_start(list, fmt);
	while (fmt[cv.i])
	{
		cv.p_nbr = -1;
		cv.w_nbr = -1;
		if (fmt[cv.i] == '%' && fmt[cv.i + 1])
			count += main_case(&list, fmt, &cv, &flg);
		else
			count += else_case(fmt, &cv);
	}
	va_end(list);
	return (count);
}
