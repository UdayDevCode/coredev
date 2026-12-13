#include <stdio.h>
#include <stdint.h>

#define TYPE(x) _Generic((x),               \
    signed char:        "signed char",     \
    unsigned char:      "unsigned char",   \
    short:              "short",           \
    unsigned short:     "unsigned short",  \
    int:                "int",             \
    unsigned int:       "unsigned int",    \
    long:               "long",            \
    unsigned long:      "unsigned long",   \
    long long:          "long long",        \
    unsigned long long: "unsigned long long", \
    default:            "other")

int main(void)
{
    uint8_t a = 10;
    uint16_t b = 20;

    int c = -1;
    unsigned int d = 1;

    long e = -1;
    long long f = -1;
    unsigned long g = 1;

    printf("a + b : %s\n", TYPE(a + b));
    printf("c + d : %s\n", TYPE(c + d));
    printf("c + e : %s\n", TYPE(c + e));
    printf("e + d : %s\n", TYPE(e + d));
    printf("f + d : %s\n", TYPE(f + d));
    printf("f + g : %s\n", TYPE(f + g));

    return 0;
}
