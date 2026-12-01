/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: plenders <plenders@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 12:02:41 by plenders          #+#    #+#             */
/*   Updated: 2026/12/01 12:02:47 by plenders         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdarg.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
void	ft_printf_c(va_list *ap, int *nbrchar);
void	ft_printf_s(va_list *ap, int *nbrchar);
void	ft_printf_u(va_list *ap, int *nbrchar);
void	ft_printf_hexa(va_list *ap, int *nbrchar, char symbol);
void	ft_printf_d(va_list *ap, int *nbrchar);
void	ft_printf_i(va_list *ap, int *nbrchar);
void	ft_printf_p(va_list *ap, int *nbrchar);
int		ft_printf_bb(char c);
void	ft_printsuccess(int printoutput, int *nbrchar);
void	ft_printf_nada(int *nbrchar);
void	ft_printf_nbr(unsigned long n, int *nbrchar, char symbol);
void	ft_printf_sub_s(char *str, int *nbrchar);

#endif
