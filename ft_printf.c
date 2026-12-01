/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:01:21 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:03:08 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include <stdarg.h>

static int	is_symbol(char c)
{
	char	symbols[10];
	int		i;

	symbols[0] = 'c';
	symbols[1] = 's';
	symbols[2] = 'u';
	symbols[3] = 'd';
	symbols[4] = 'i';
	symbols[5] = 'p';
	symbols[6] = 'x';
	symbols[7] = 'X';
	symbols[8] = '%';
	symbols[9] = '\0';
	i = 0;
	while (symbols[i])
	{
		if (symbols[i] == c)
			return (1);
		i++;
	}
	return (0);
}

static void	ft_triage(va_list *ap, char symbol, int *nbrchar)
{
	if (symbol == 'c')
		ft_printf_c(ap, nbrchar);
	if (symbol == 's')
		ft_printf_s(ap, nbrchar);
	if (symbol == 'u')
		ft_printf_u(ap, nbrchar);
	if (symbol == 'd')
		ft_printf_d(ap, nbrchar);
	if (symbol == 'i')
		ft_printf_i(ap, nbrchar);
	if (symbol == 'p')
		ft_printf_p(ap, nbrchar);
	if (symbol == 'x' || symbol == 'X')
		ft_printf_hexa(ap, nbrchar, symbol);
	if (symbol == '%')
		ft_printf_nada(nbrchar);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	size_t	i;
	int		nbrchar;

	nbrchar = 0;
	i = 0;
	va_start(ap, format);
	while (format[i] && nbrchar != -1)
	{
		if (format[i] == '%' && is_symbol(format[i + 1]) == 1)
		{
			ft_triage(&ap, format[i + 1], &nbrchar);
			i = i + 2;
		}
		else
		{
			ft_printsuccess(ft_printf_bb(format[i]), &nbrchar);
			i++;
		}
	}
	va_end(ap);
	return (nbrchar);
}

/*#include <stdio.h>

int	main(void)
{
	int				r1;
	int				r2;
	//char			x;
	char			*y;
	char			*z;
	char			*str = "ab";
	char			*str2 = "cd";
	unsigned int	n;
	char			*format = "a = %X & %%%% & b = %s a l'adresse %p.100%\n";
	
	//x = 'x';
	y = str;
	z = str2;
	n = 3452507;
	r1 = ft_printf(format, n, y, &z);
	r2 = printf(format, n, y, &z);
	// r1 = ft_printf("");
	// r2 = printf("");
	printf("nbr of characters with mine vs printf: %d & %d\n", r1, r2);
	return (0);
}*/
