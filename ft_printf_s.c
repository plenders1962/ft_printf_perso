/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_s.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:04:07 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:04:11 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_printf_sub_s(char *str, int *nbrchar)
{
	int	i;

	i = 0;
	while (str[i] && *nbrchar != -1)
	{
		ft_printsuccess(ft_printf_bb(str[i]), nbrchar);
		i++;
	}
}

void	ft_printf_s(va_list *ap, int *nbrchar)
{
	char	*s;

	s = va_arg(*ap, char *);
	if (s == NULL)
		s = "(null)";
	ft_printf_sub_s(s, nbrchar);
}
