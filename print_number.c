#include "main.h"

/**
 * print_unsigned_recursive - prints an unsigned integer digit by digit
 * @n: unsigned integer to print
 *
 * Return: number of characters printed
 */
int print_unsigned_recursive(unsigned int n)
{
	int count = 0;
	char digit;

	if (n / 10 > 0)
		count += print_unsigned_recursive(n / 10);

	digit = (n % 10) + '0';
	count += write(1, &digit, 1);

	return (count);
}

/**
 * print_int - prints a signed base-10 integer (%d and %i)
 * @args: variadic argument list containing an int
 *
 * Return: number of characters printed
 */
int print_int(va_list args)
{
	int n = va_arg(args, int);
	unsigned int mag;
	int count = 0;
	char minus = '-';

	if (n < 0)
	{
		count += write(1, &minus, 1);
		mag = (unsigned int)(-(long)n);
	}
	else
	{
		mag = (unsigned int)n;
	}

	count += print_unsigned_recursive(mag);
	return (count);
}
