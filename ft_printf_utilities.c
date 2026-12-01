/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utilities.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:03:40 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:03:44 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printf_bb(char c)
{
	return (write (1, &c, 1));
}

void	ft_printsuccess(int printoutput, int *nbrchar)
{
	if (printoutput != -1)
		*nbrchar = *nbrchar + printoutput;
	else
		*nbrchar = -1;
}

void	ft_printf_nada(int *nbrchar)
{
	ft_printsuccess(ft_printf_bb('%'), nbrchar);
}
