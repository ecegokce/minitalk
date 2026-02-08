/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: egokce <egokce@student.42kocaeli.com.tr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/18 16:23:04 by egokce            #+#    #+#             */
/*   Updated: 2024/12/20 12:41:13 by egokce           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_string(char *str)
{
	int	len;

	len = 0;
	if (str == NULL)
	{
		if (write(1, "(null)", 6) == -1)
			return (-1);
		return (6);
	}
	while (str[len] != '\0')
	{
		if (write(1, &str[len], 1) == -1)
			return (-1);
		len++;
	}
	return (len);
}

int	ft_hex(unsigned int number, char c)
{
	int	len;
	int	tmp;

	len = 0;
	if (number >= 16)
	{
		tmp = ft_hex(number / 16, c);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (c == 'x')
	{
		if (write(1, &"0123456789abcdef"[number % 16], 1) == -1)
			return (-1);
	}
	else if (c == 'X')
	{
		if (write(1, &"0123456789ABCDEF"[number % 16], 1) == -1)
			return (-1);
	}
	return (len + 1);
}

int	ft_pointer(unsigned long number, int i)
{
	int	len;
	int	tmp;

	len = 0;
	if (number == 0)
		return (write(1, "(nil)", 5));
	if (i == 1)
	{
		if (write(1, "0x", 2) == -1)
			return (-1);
		len += 2;
		i = 0;
	}
	if (number >= 16)
	{
		tmp = ft_pointer(number / 16, i);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (write(1, &"0123456789abcdef"[number % 16], 1) == -1)
		return (-1);
	return (len + 1);
}

int	ft_integer(int number)
{
	int	len;
	int	tmp;

	len = 0;
	if (number == -2147483648)
		return (write(1, &"-2147483648", 11));
	else if (number < 0)
	{
		if (write(1, "-", 1) == -1)
			return (-1);
		number = number * (-1);
		len++;
	}
	if (10 <= number)
	{
		tmp = ft_integer(number / 10);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (write(1, &"0123456789"[number % 10], 1) == -1)
		return (-1);
	return (len + 1);
}

int	ft_unsignedint(unsigned int number)
{
	int	len;
	int	tmp;

	len = 0;
	if (10 <= number)
	{
		tmp = ft_unsignedint(number / 10);
		if (tmp == -1)
			return (-1);
		len += tmp;
	}
	if (write(1, &"0123456789"[number % 10], 1) == -1)
		return (-1);
	return (len + 1);
}
