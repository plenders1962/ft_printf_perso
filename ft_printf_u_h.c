/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_u_h.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:04:29 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:04:33 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

char	ft_transform_aux(unsigned long aux, char symbol)
{
	char	c;

	if (aux > 9)
		c = aux - 10 + 'a' * (symbol == 'x') + 'A' * (symbol == 'X');
	else
		c = aux + '0';
	return (c);
}

void	ft_printf_nbr(unsigned long n, int *nbrchar, char symbol)
{
	unsigned long	aux;
	unsigned long	base;

	base = 10;
	if (symbol == 'x' || symbol == 'X')
		base = 16;
	aux = n % base;
	if (n >= base)
	{
		n = n / base;
		ft_printf_nbr (n, nbrchar, symbol);
		if (*nbrchar == -1)
			return ;
	}
	ft_printsuccess(ft_printf_bb(ft_transform_aux(aux, symbol)), nbrchar);
}

void	ft_printf_u(va_list *ap, int *nbrchar)
{
	unsigned long	n;

	n = va_arg(*ap, unsigned int);
	ft_printf_nbr(n, nbrchar, 'u');
}

void	ft_printf_hexa(va_list *ap, int *nbrchar, char symbol)
{
	unsigned long	n;

	n = va_arg(*ap, unsigned int);
	ft_printf_nbr(n, nbrchar, symbol);
}
