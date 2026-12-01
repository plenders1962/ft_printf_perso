/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_d_i_p.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:04:47 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:04:50 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_printf_d(va_list *ap, int *nbrchar)
{
	signed long	n;

	n = va_arg(*ap, int);
	if (n < 0)
	{
		ft_printsuccess(ft_printf_bb('-'), nbrchar);
		if (*nbrchar == -1)
			return ;
		n = -n;
	}
	ft_printf_nbr((unsigned long)n, nbrchar, 'd');
}

void	ft_printf_i(va_list *ap, int *nbrchar)
{
	ft_printf_d(ap, nbrchar);
}

void	ft_printf_p(va_list *ap, int *nbrchar)
{
	unsigned long	n;

	n = (unsigned long)va_arg(*ap, void *);
	if (n == 0)
	{
		ft_printf_sub_s("(nil)", nbrchar);
		return ;
	}
	ft_printf_sub_s("0x", nbrchar);
	if (*nbrchar == -1)
		return ;
	ft_printf_nbr(n, nbrchar, 'x');
}
