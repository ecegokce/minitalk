/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egokce <egokce@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:23:02 by egokce            #+#    #+#             */
/*   Updated: 2024/12/20 12:40:54 by egokce           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

int	ft_string(char *str);
int	ft_hex(unsigned int number, char c);
int	ft_pointer(unsigned long number, int i);
int	ft_integer(int number);
int	ft_unsignedint(unsigned int number);
int	ft_printf(const char *str, ...);

#endif
