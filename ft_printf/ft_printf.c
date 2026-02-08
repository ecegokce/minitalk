/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egokce <egokce@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:22:59 by egokce            #+#    #+#             */
/*   Updated: 2024/12/21 16:34:13 by egokce           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h> 
#include "ft_printf.h"
#include <stdarg.h>

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_check(char str)
{
	if (str == 'c' || str == 'd' || str == 'i' || str == 'u' || str == '%')
		return (1);
	else if (str == 's' || str == 'x' || str == 'X' || str == 'p')
		return (1);
	return (0);
}

int	ft_format(va_list *arg, char c)
{
	if (c == '%')
		return (ft_putchar('%'));
	else if (c == 'c')
		return (ft_putchar(va_arg(*arg, int)));
	else if (c == 's')
		return (ft_string(va_arg(*arg, char *)));
	else if (c == 'p')
		return (ft_pointer(va_arg(*arg, unsigned long), 1));
	else if (c == 'd' || c == 'i')
		return (ft_integer(va_arg(*arg, int)));
	else if (c == 'u')
		return (ft_unsignedint(va_arg(*arg, int)));
	else if (c == 'x' || c == 'X')
		return (ft_hex(va_arg(*arg, int), c));
	return (0);
}

int	ft_process_format(const char *str, va_list *arg, int *c)
{
	int	i;
	int	tmp;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] == '%' && (ft_check(str[i + 1]) == 1))
		{
			tmp = ft_format(arg, str[++i]);
			if (tmp == -1)
				return (-1);
			*c += tmp;
			i++;
		}
		else if (str[i] == '%' && ft_check(str[i + 1]) == 0)
			return (-1);
		else if (str[i] != '%')
		{
			if (ft_putchar(str[i]) == -1)
				return (-1);
			(*c)++;
			i++;
		}
	}
	return (i);
}

int	ft_printf(const char *str, ...)
{
	va_list	arg;
	int		count;

	count = 0;
	if (str == NULL)
		return (-1);
	va_start(arg, str);
	if (ft_process_format(str, &arg, &count) == -1)
	{
		va_end(arg);
		return (-1);
	}
	va_end(arg);
	return (count);
}
