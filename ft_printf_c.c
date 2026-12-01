/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_c.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:03:56 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:03:59 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_printf_c(va_list *ap, int *nbrchar)
{
	ft_printsuccess(ft_printf_bb(va_arg(*ap, int)), nbrchar);
}
