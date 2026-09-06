#include <string.h>

void *strcpy(char *restrict dstptr, const char *restrict srcptr)
{
    size_t i = 0;
    while ((dstptr[i] = srcptr[i]) != '\0')
        i++;
    return dstptr;
}