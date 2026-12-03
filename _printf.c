#include "main.h"

/**
 * _printf - produces output according to a format
 * @format: format string
 *
 * Return: number of characters printed
 */
int _printf(const char *format, ...)
{
	va_list args;
	int i, count = 0;
	char *str;
	char c;

	if (format == NULL)
		return (-1);

	va_start(args, format);

	for (i = 0; format[i] != '\0'; i++)
	{
		if (format[i] != '%')
		{
			write(1, &format[i], 1);
			count++;
		}
		else if (format[i + 1] == 'c')
		{
			c = va_arg(args, int);
			write(1, &c, 1);
			count++;
			i++;
		}
		else if (format[i + 1] == 's')
		{
			str = va_arg(args, char *);
			if (str == NULL)
				str = "(null)";
			while (*str)
			{
				write(1, str, 1);
				count++;
				str++;
			}
			i++;
		}
		else if (format[i + 1] == '%')
		{
			write(1, "%", 1);
			count++;
			i++;
	
         	}

                else if (format[i + 1] == '\0')
{
    break;
}
else
{
    write(1, &format[i], 1);
    count++;

    if (format[i + 1] != '\0')
    {
        write(1, &format[i + 1], 1);
        count++;
        i++;
    }
}

	}



	va_end(args);
	return (count);
}
