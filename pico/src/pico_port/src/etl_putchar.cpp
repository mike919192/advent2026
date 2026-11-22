#include <cstdio>

extern "C" {
void etl_putchar(int c)
{
    putchar(c);
}
}