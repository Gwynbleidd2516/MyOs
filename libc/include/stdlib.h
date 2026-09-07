#ifndef _STDLIB_H
#define _STDLIB_H 1

#include <sys/cdefs.h>

#ifdef __cplusplus
extern "C"
{
#endif

    __attribute__((__noreturn__)) void abort(void);

    double atof(const char *nptr);
    int atoi(const char *nptr);
    long atol(const char *nptr);
    long long atoll(const char *nptr); /* только C99 и новее */

    // double strtod(const char *restrict nptr, char **restrict endptr);
    // float strtof(const char *restrict nptr, char **restrict endptr);        /* C99 */
    // long double strtold(const char *restrict nptr, char **restrict endptr); /* C99 */

    long int strtol(const char *restrict nptr, char **restrict endptr, int base);
    long long int strtoll(const char *restrict nptr, char **restrict endptr, int base); /* C99 */

    unsigned long int strtoul(const char *restrict nptr, char **restrict endptr, int base);
    unsigned long long int strtoull(const char *restrict nptr, char **restrict endptr, int base); /* C99 */

    char *itoa(int value, char *str, int base);
    char *ltoa(long value, char *str, int base);
    char *utoa(unsigned int value, char *str, int base);
    char *ultoa(unsigned long value, char *str, int base);

    /* ---------- Преобразование чисел с плавающей точкой → строки ---------- */
    char *fcvt(double value, int ndigit, int *decpt, int *sign);
    char *ecvt(double value, int ndigit, int *decpt, int *sign);
    char *gcvt(double value, int ndigit, char *buf);

    /* Дополнительные удобные функции (с собственным буфером и точностью) */
    char *dtoa(double value, char *str, int precision);
    char *dtoe(double value, char *str, int precision);
    char *dtog(double value, char *str, int precision);

    /* Обёртки для float и long double */
    char *ftoa(float value, char *str, int precision);
    char *ldtoa(long double value, char *str, int precision);

#ifdef __cplusplus
}
#endif

#endif
