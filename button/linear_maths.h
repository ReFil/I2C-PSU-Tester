#include "stdint.h"

typedef struct
{
    int16_t mantissa : 11;
    int16_t exponent : 5;
} linear11_t;

typedef union
{
    linear11_t linear;
    uint16_t raw;
} linear11_val_t;


inline double linear11_to_double(linear11_val_t t)
{
    return t.linear.mantissa * (double)(1 << t.linear.exponent);
}