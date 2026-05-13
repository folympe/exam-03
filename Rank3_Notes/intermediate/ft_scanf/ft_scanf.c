/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_scanf.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: viotocqu <viotocqu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/17 13:39:20 by viotocqu          #+#    #+#             */
/*   Updated: 2026/03/21 09:05:49 by viotocqu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdarg.h>
#include <stdio.h>
#include <ctype.h>

int	match_space(FILE *f)
{
	int	c;

	while ((c = fgetc(f)) != EOF)
		if (!isspace(c))
			return (ungetc(c, f), 0);
	if (ferror(f))
		return (-1);
	return (0);
}

int	match_char(FILE *f, char c)
{
	int	ch;

	ch = fgetc(f);
	if (ch == EOF)
	{
		if (ferror(f))
			return (-1);
		return (0);
	}
	if (ch == c)
		return (1);
	else
		return (ungetc(ch, f), 0);
}

int	scan_char(FILE *f, va_list ap)
{
	int		c;
	char	*dest;

	c = fgetc(f);
	if (c == EOF)
	{
		if (ferror(f))
			return (-1);
		return (0);
	}
	dest = va_arg(ap, char *);
	*dest = (char)c;
	return (1);
}

int	scan_int(FILE *f, va_list ap)
{
	int	c;
	int	sign;
	int	value;
	int	read;
	int	*dest;

	c = fgetc(f);
	while (c != EOF && isspace(c))
		c = fgetc(f);
	if (c == EOF)
	{
		if (ferror(f))
			return (-1);
		return (0);
	}
	sign = 1;
	if (c == '-')
		sign = -1;
	else if (c != '+')
		ungetc(c, f);
	read = 0;
	value = 0;
	while ((c = fgetc(f)) != EOF)
	{
		if (isdigit(c))
		{
			value = value * 10 + (c - '0');
			read++;
		}
		else
		{
			ungetc(c, f);
			break;
		}
	}
	if (ferror(f))
		return (-1);
	if (read == 0)
		return (0);
	dest = va_arg(ap, int *);
	*dest = value * sign;
	return (1)
}

int	scan_string(FILE *f, va_list ap)
{
	int		c;
	char	*dest;
	int		i;

	c = fgetc(f);
	while (c != EOF && isspace(c))
		c = fgetc(f);
	if (c == EOF)
	{
		if (ferror(f))
			return (-1);
		return (0);
	}
	ungetc(c, f);
	dest = va_arg(ap, char *);
	i = 0;
	while ((c = fgetc(f)) != EOF)
	{
		if (isspace(c))
		{
			ungetc(c, f);
			break;
		}
		*dest++ = (char)c;
		i++;
	}
	if (ferror(f))
		return (-1);
	if (i == 0)
		return (0);
	*dest = '\0';
	return (1);
}

int	match_conv(FILE *f, const char **format, va_list ap)
{
	switch (**format)
	{
		case 'c':
			return scan_char(f, ap);
		case 'd':
			return scan_int(f, ap);
		case 's':
			return scan_string(f, ap);
		default:
			return -1;
	}
}

int	ft_vfscanf(FILE *f, const char *format, va_list ap)
{
	int	nconv = 0;

	int	c = fgetc(f);
	if (c == EOF)
		return EOF;
	ungetc(c, f);

	while (*format)
	{
		if (*format == '%')
		{
			format++;
			if (match_conv(f, &format, ap) != 1)
				break;
			else
				nconv++;
		}
		else if (isspace(*format))
			match_space(f);
		else if (match_char(f, *format) != 1)
			break;
		format++;
	}

	if (ferror(f))
		return EOF;
	return nconv;
}

int	ft_scanf(const char *format, ...)
{
	va_list	ap;
	va_start(ap, format);
	int	ret = ft_vfscanf(stdin, format, ap);
	va_end(ap);
	return ret;
}
