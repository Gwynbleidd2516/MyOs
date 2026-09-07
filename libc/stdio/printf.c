#include <limits.h>
#include <stdbool.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

char *ptr_to_hex_string(char *buf, size_t buf_sz, const void *ptr)
{
	uintptr_t addr = (uintptr_t)ptr;
	size_t num_digits = sizeof(uintptr_t) * 2;
	size_t required_sz = 2 + num_digits + 1;

	if (buf_sz < required_sz)
	{
		return NULL;
	}

	buf[0] = '0';
	buf[1] = 'x';

	const char hex_chars[] = "0123456789abcdef";

	for (size_t i = 0; i < num_digits; i++)
	{
		size_t digit = addr & 0xF;
		buf[2 + num_digits - 1 - i] = hex_chars[digit];
		addr >>= 4;
	}

	buf[required_sz - 1] = '\0';

	return buf;
}

static bool print(const char *data, size_t length)
{
	const unsigned char *bytes = (const unsigned char *)data;
	for (size_t i = 0; i < length; i++)
		if (putchar(bytes[i]) == EOF)
			return false;
	return true;
}

int printf(const char *restrict format, ...)
{
	enum State
	{
		NORMAL,
		FORMAT_SPECIFIER
	};
	va_list parameters;
	va_start(parameters, format);

	enum State state = NORMAL;
	int written = 0;

	while (*format != '\0')
	{
		// size_t maxrem = INT_MAX - written;
		if (*format != '%')
		{
			putchar(*format);
			format++;
			continue;
		}
		format++;
		if (state == NORMAL)
			state = FORMAT_SPECIFIER;
		else if (state == FORMAT_SPECIFIER)
			state = NORMAL;

		if (state == FORMAT_SPECIFIER)
		{
			char buffer[256];
			char *pointer;
			char sign[2] = {*format, *(format + 1)};
			switch (*format)
			{
			case 'd':
				pointer = itoa(va_arg(parameters, int), buffer, 10);
				print(pointer, strlen(pointer));
				break;
			case 'u':
				pointer = utoa(va_arg(parameters, unsigned int), buffer, 10);
				print(pointer, strlen(pointer));
				break;
			case 'l':
				pointer = itoa(va_arg(parameters, long), buffer, 10);
				print(pointer, strlen(pointer));
				break;
			case 'c':
				putchar(*format);
				break;
			case 'x':
			case 'X':
				pointer = itoa(va_arg(parameters, int), buffer, 16);
				print(pointer, strlen(pointer));
				break;
			case 'o':
				pointer = itoa(va_arg(parameters, int), buffer, 8);
				print(pointer, strlen(pointer));
				break;
			case 'p':
				pointer = ptr_to_hex_string(buffer, 256, va_arg(parameters, void *));
				print(pointer, strlen(pointer));
				break;
			case 'z':
				pointer = utoa(va_arg(parameters, size_t), buffer, 10);
				print(pointer, strlen(pointer));
				break;
			case 's':
				pointer = va_arg(parameters, char *);
				print(pointer, strlen(pointer));
				break;
			case 'f':
				pointer = dtog(va_arg(parameters, double), buffer, 10);
				print(pointer, strlen(pointer));
				break;
			case 'e':
			case 'E':
				pointer = dtoe(va_arg(parameters, double), buffer, 10);
				print(pointer, strlen(pointer));
				break;

			default:
				putchar(*format);
				break;
			}
			format++;
			state = NORMAL;
		}
	}

	va_end(parameters);
	return written;
}