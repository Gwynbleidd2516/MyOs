#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <float.h>

__attribute__((__noreturn__)) void abort(void)
{
#if defined(__is_libk)
	// TODO: Add proper kernel panic.
	printf("kernel: panic: abort()\n");
#else
	// TODO: Abnormally terminate the process as if by SIGABRT.
	printf("abort()\n");
#endif
	while (1)
	{
	}
	__builtin_unreachable();
}

static inline int isspace(int c)
{
	return (c == ' ' || c == '\t' || c == '\n' ||
			c == '\v' || c == '\f' || c == '\r');
}

static inline int isdigit(int c)
{
	return (c >= '0' && c <= '9');
}

static inline int isalpha(int c)
{
	return ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'));
}

static inline int toupper(int c)
{
	if (c >= 'a' && c <= 'z')
		return c - 'a' + 'A';
	return c;
}

static int digit_value(int c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'A' && c <= 'Z')
		return c - 'A' + 10;
	if (c >= 'a' && c <= 'z')
		return c - 'a' + 10;
	return -1;
}

static unsigned long long strtoull_internal(const char *restrict nptr,
											char **restrict endptr,
											int base, int *sign)
{
	const char *s = nptr;
	unsigned long long result = 0;
	int overflow = 0;

	while (isspace(*s))
		s++;

	*sign = 1;
	if (*s == '-')
	{
		*sign = -1;
		s++;
	}
	else if (*s == '+')
		s++;

	if (base == 0)
	{
		if (*s == '0')
		{
			s++;
			if (*s == 'x' || *s == 'X')
			{
				base = 16;
				s++;
			}
			else
			{
				base = 8;
			}
		}
		else
		{
			base = 10;
		}
	}
	else if (base == 16 && *s == '0' && (*(s + 1) == 'x' || *(s + 1) == 'X'))
	{
		s += 2;
	}

	unsigned long long cutoff = (unsigned long long)ULLONG_MAX / base;
	unsigned int cutlim = (unsigned int)((unsigned long long)ULLONG_MAX % base);

	const char *start = s;
	int any = 0;

	while (1)
	{
		int v = digit_value(*s);
		if (v < 0 || v >= base)
			break;

		if (result > cutoff || (result == cutoff && (unsigned int)v > cutlim))
		{
			overflow = 1;
		}
		else
		{
			result = result * base + v;
		}
		s++;
		any = 1;
	}

	if (!any)
		s = start;

	if (endptr)
		*endptr = (char *)s;

	if (overflow)
	{
		return ULLONG_MAX;
	}
	return result;
}

double atof(const char *nptr)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, NULL, 10, &sign);
	if (sign == 1 && val > INT_MAX)
		return INT_MAX;
	if (sign == -1 && val > (unsigned long long)INT_MAX + 1)
		return INT_MIN;
	return (int)(sign * (long long)val);
}

int atoi(const char *nptr)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, NULL, 10, &sign);
	if (sign == 1 && val > LONG_MAX)
		return LONG_MAX;
	if (sign == -1 && val > (unsigned long long)LONG_MAX + 1)
		return LONG_MIN;
	return (long)(sign * (long long)val);
}

long atol(const char *nptr)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, NULL, 10, &sign);
	if (sign == 1 && val > LONG_MAX)
		return LONG_MAX;
	if (sign == -1 && val > (unsigned long long)LONG_MAX + 1)
		return LONG_MIN;
	return (long)(sign * (long long)val);
}

long long atoll(const char *nptr)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, NULL, 10, &sign);
	if (sign == 1 && val > LLONG_MAX)
		return LLONG_MAX;
	if (sign == -1 && val > (unsigned long long)LLONG_MAX + 1)
		return LLONG_MIN;
	return (long long)(sign * (long long)val);
}

long int strtol(const char *restrict nptr, char **restrict endptr, int base)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, endptr, base, &sign);
	if (sign == 1 && val > LONG_MAX)
		return LONG_MAX;
	if (sign == -1 && val > (unsigned long long)LONG_MAX + 1)
		return LONG_MIN;
	return (long)(sign * (long long)val);
}

long long int strtoll(const char *restrict nptr, char **restrict endptr, int base)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, endptr, base, &sign);
	if (sign == 1 && val > LLONG_MAX)
		return LLONG_MAX;
	if (sign == -1 && val > (unsigned long long)LLONG_MAX + 1)
		return LLONG_MIN;
	return (long long)(sign * (long long)val);
}

unsigned long int strtoul(const char *restrict nptr, char **restrict endptr, int base)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, endptr, base, &sign);
	if (val > ULONG_MAX)
		return ULONG_MAX;
	return (unsigned long)val;
}

unsigned long long int strtoull(const char *restrict nptr, char **restrict endptr, int base)
{
	int sign;
	unsigned long long val = strtoull_internal(nptr, endptr, base, &sign);
	return val;
}

static long double strtold_internal(const char *restrict nptr,
									char **restrict endptr)
{
	const char *s = nptr;
	long double result = 0.0L;
	long double sign = 1.0L;
	int any = 0;

	while (isspace(*s))
		s++;

	if (*s == '-')
	{
		sign = -1.0L;
		s++;
	}
	else if (*s == '+')
		s++;

	/* Целая часть */
	while (isdigit(*s))
	{
		result = result * 10.0L + (*s - '0');
		s++;
		any = 1;
	}

	if (*s == '.')
	{
		s++;
		long double frac = 0.0L;
		long double div = 1.0L;
		while (isdigit(*s))
		{
			frac = frac * 10.0L + (*s - '0');
			div *= 10.0L;
			s++;
			any = 1;
		}
		result += frac / div;
	}

	if (*s == 'e' || *s == 'E')
	{
		s++;
		int exp_sign = 1;
		if (*s == '-')
		{
			exp_sign = -1;
			s++;
		}
		else if (*s == '+')
			s++;

		int exp_val = 0;
		while (isdigit(*s))
		{
			exp_val = exp_val * 10 + (*s - '0');
			s++;
		}

		long double mul = 1.0L;
		for (int i = 0; i < exp_val; i++)
			mul *= 10.0L;
		if (exp_sign == 1)
			result *= mul;
		else
			result /= mul;
	}

	if (!any && endptr)
		*endptr = (char *)nptr;
	else if (endptr)
		*endptr = (char *)s;

	return sign * result;
}

static char *ultoa_internal(unsigned long value, char *str, int base)
{
	if (base < 2 || base > 36)
	{
		str[0] = '\0';
		return str;
	}
	char *p = str;
	unsigned long num = value;
	char buf[64];
	int i = 0;
	do
	{
		int digit = num % base;
		buf[i++] = (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
		num /= base;
	} while (num > 0);

	while (i > 0)
	{
		*p++ = buf[--i];
	}
	*p = '\0';
	return str;
}

char *itoa(int value, char *str, int base)
{
	if (base == 10 && value < 0)
	{
		str[0] = '-';
		ultoa_internal((unsigned long)(-value), str + 1, base);
	}
	else
	{
		ultoa_internal((unsigned long)value, str, base);
	}
	return str;
}

char *ltoa(long value, char *str, int base)
{
	if (base == 10 && value < 0)
	{
		str[0] = '-';
		ultoa_internal((unsigned long)(-value), str + 1, base);
	}
	else
	{
		ultoa_internal((unsigned long)value, str, base);
	}
	return str;
}

char *utoa(unsigned int value, char *str, int base)
{
	return ultoa_internal((unsigned long)value, str, base);
}

char *ultoa(unsigned long value, char *str, int base)
{
	return ultoa_internal(value, str, base);
}

#define IS_NAN(x) ((x) != (x))
#define IS_INF(x) ((x) > DBL_MAX || (x) < -DBL_MAX)

static long long round_to_long_long(double x)
{
	return (x >= 0.0) ? (long long)(x + 0.5) : (long long)(x - 0.5);
}

static void split_double(double value, long long *ip, double *fp)
{
	*ip = (long long)value;
	*fp = value - (double)(*ip);
}

static char *double_to_fixed(double value, char *str, int precision, int *decpt, int *sign)
{
	if (str == NULL)
		return NULL;

	if (IS_NAN(value))
	{
		strcpy(str, "nan");
		if (decpt)
			*decpt = 0;
		if (sign)
			*sign = 0;
		return str;
	}
	if (IS_INF(value))
	{
		if (value > 0)
			strcpy(str, "inf");
		else
			strcpy(str, "-inf");
		if (decpt)
			*decpt = 0;
		if (sign)
			*sign = (value < 0);
		return str;
	}

	*sign = (value < 0);
	if (*sign)
		value = -value;

	long long intpart;
	double fracpart;
	split_double(value, &intpart, &fracpart);

	double multiplier = 1.0;
	for (int i = 0; i < precision; i++)
		multiplier *= 10.0;
	double rounded = fracpart * multiplier + 0.5;
	long long frac_int = (long long)rounded;
	if (frac_int >= (long long)multiplier)
	{
		frac_int = 0;
		intpart++;
	}

	char temp[64];
	char *p = temp;
	if (intpart == 0)
	{
		*p++ = '0';
	}
	else
	{
		long long n = intpart;
		char rev[32];
		int idx = 0;
		while (n > 0)
		{
			rev[idx++] = '0' + n % 10;
			n /= 10;
		}
		while (idx > 0)
			*p++ = rev[--idx];
	}

	int dot_pos = (int)(p - temp);

	if (precision > 0)
	{
		*p++ = '.';
		char frac_buf[32];
		int fi = 0;
		long long f = frac_int;
		for (int i = 0; i < precision; i++)
		{
			frac_buf[fi++] = '0' + (f % 10);
			f /= 10;
		}
		while (fi > 0)
			*p++ = frac_buf[--fi];
	}
	*p = '\0';

	char *out = str;
	if (*sign)
		*out++ = '-';
	strcpy(out, temp);

	if (decpt)
		*decpt = dot_pos + (*sign ? 1 : 0);
	if (sign)
		*sign = *sign;
	return str;
}

char *fcvt(double value, int ndigit, int *decpt, int *sign)
{
	static char buffer[128];
	return double_to_fixed(value, buffer, ndigit, decpt, sign);
}

char *ecvt(double value, int ndigit, int *decpt, int *sign)
{
	static char buffer[128];
	return dtoe(value, buffer, ndigit);
}

char *gcvt(double value, int ndigit, char *buf)
{
	double absv = value < 0 ? -value : value;
	if (absv == 0.0)
	{
		dtoa(value, buf, ndigit);
		return buf;
	}
	int exp = 0;
	double tmp = absv;
	if (tmp >= 1.0)
	{
		while (tmp >= 10.0)
		{
			tmp /= 10.0;
			exp++;
		}
	}
	else
	{
		while (tmp < 1.0)
		{
			tmp *= 10.0;
			exp--;
		}
	}
	if (exp < -4 || exp > ndigit)
	{
		return dtoe(value, buf, ndigit);
	}
	else
	{
		return dtoa(value, buf, ndigit);
	}
}

char *dtoa(double value, char *str, int precision)
{
	int decpt, sign;
	return double_to_fixed(value, str, precision, &decpt, &sign);
}

char *dtoe(double value, char *str, int precision)
{
	if (str == NULL)
		return NULL;

	if (IS_NAN(value))
	{
		strcpy(str, "nan");
		return str;
	}
	if (IS_INF(value))
	{
		if (value > 0)
			strcpy(str, "inf");
		else
			strcpy(str, "-inf");
		return str;
	}

	int sign = (value < 0);
	if (sign)
		value = -value;

	int exponent = 0;
	if (value == 0.0)
	{
		exponent = 0;
	}
	else if (value >= 1.0)
	{
		while (value >= 10.0)
		{
			value /= 10.0;
			exponent++;
		}
	}
	else
	{
		while (value < 1.0)
		{
			value *= 10.0;
			exponent--;
		}
	}

	char mantissa[64];
	double_to_fixed(value, mantissa, precision, NULL, NULL);

	char *out = str;
	if (sign)
		*out++ = '-';
	strcpy(out, mantissa);
	out += strlen(mantissa);
	*out++ = 'e';
	*out++ = (exponent >= 0) ? '+' : '-';
	if (exponent < 0)
		exponent = -exponent;
	char exp_buf[16];
	char *ep = exp_buf;
	if (exponent == 0)
	{
		*ep++ = '0';
	}
	else
	{
		char rev[16];
		int idx = 0;
		while (exponent > 0)
		{
			rev[idx++] = '0' + exponent % 10;
			exponent /= 10;
		}
		while (idx > 0)
			*ep++ = rev[--idx];
	}
	*ep = '\0';
	strcpy(out, exp_buf);
	return str;
}

char *dtog(double value, char *str, int precision)
{
	return gcvt(value, precision, str);
}

char *ftoa(float value, char *str, int precision)
{
	return dtoa((double)value, str, precision);
}

char *ldtoa(long double value, char *str, int precision)
{
	return dtoa((double)value, str, precision);
}
