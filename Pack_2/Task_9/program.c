//Рациональное число имеет конечное представление в системе счисления с основанием b 
//тогда и только тогда, когда все простые множители его несократимого знаменателя входят в разложение основания b.


//цепные дроби
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>


typedef enum NigthFoxStatus {
    NIGNT_FOX_INVALID_VALUE,
    NIGHT_FOX_MEMORY_ERROR,
    NIGNT_FOX_NUMBER_OK
} NigthFoxStatus;

typedef enum IsPrimeStatus {
    PRIME,
    COMPOSITE
}IsPrimeStatus;

typedef struct Result {
    long double value;
    char flag; //1 - бесконечно 0 - конечное
} Result;

NigthFoxStatus night_fox(const int base, int count, Result **result, ...);
IsPrimeStatus is_prime(const long num);
int continued_fraction(long double value, long long *numerator, long long *denominator);

int main(void) {

    long double x = 0.123456L;
    long double y = 0.125L;
    long double z = 0.2L;
    int count = 1;
    int base = 3;

    Result *result = NULL;
    size_t size;

    NigthFoxStatus status = night_fox(base, count, &result, 1.0 / 3.0 );

    if (status != NIGNT_FOX_NUMBER_OK) {
        printf("Error\n");
        free(result);
        return 1;
    }

    //1 - бесконечно 0 - конечное
    for (int i = 0; i < count;  i ++) {
        if (result[i].flag == 1) {
            printf("%d %Lf - infinit\n", base, result[i].value);
        } else {
            printf("%d %Lf - finit\n", base, result[i].value);
        }
    }

    free(result);

    return 0;

}


NigthFoxStatus night_fox(const int base, int count, Result **result, ...) {

    if (base < 2 || base > 36 ||
        count <= 0 || result == NULL) {

        return NIGNT_FOX_INVALID_VALUE;
    }

    *result = NULL;

    Result *buffer_result = calloc(count, sizeof(Result));

    if (buffer_result == NULL) {
        return NIGHT_FOX_MEMORY_ERROR;
    }

    va_list values;
    va_start(values, result);

    for (int i = 0; i < count; i++) {

        long double value = va_arg(values, long double);

        if (!isfinite(value) ||
            value >= 1.0L || value <= 0.0L) {

            free(buffer_result);
            va_end(values);

            return NIGNT_FOX_INVALID_VALUE;
        }

        long long numerator;
        long long denominator;

        if (!continued_fraction(value,
                                &numerator,
                                &denominator)) {

            free(buffer_result);
            va_end(values);

            return NIGNT_FOX_INVALID_VALUE;
        }

        buffer_result[i].value = value;

        for (int j = 2; j <= base; j++) {

            if (base % j == 0) {

                while (denominator % j == 0) {
                    denominator /= j;
                }
            }
        }

        buffer_result[i].flag = (denominator != 1);
    }

    va_end(values);

    *result = buffer_result;

    return NIGNT_FOX_NUMBER_OK;
}


IsPrimeStatus is_prime(const long num) {
    if (num < 2) {
        return COMPOSITE;
    }

    for (long i = 2; i <= num / i; i++) {
        if (num % i == 0) {
            return COMPOSITE;
        }
    }

    return PRIME;
}

int continued_fraction(long double value, long long *numerator, long long *denominator) {

    const long double EPS = 1e-15L;
    const long long MAX_DEN = 1000000000000LL;

    long long p0 = 0;
    long long p1 = 1;

    long long q0 = 1;
    long long q1 = 0;

    long double x = value;

    for (int i = 0; i < 100; i++) {

        long double integer_part = floorl(x); //floorl() округляет число вниз

        if (integer_part > MAX_DEN) {
            break;
        }

        long long a = (long long)integer_part;


        if (q1 != 0 && a > (MAX_DEN - q0) / q1) {
            break;
        }

        long long p = a * p1 + p0;
        long long q = a * q1 + q0;

        long double approximation = (long double)p / q;

        if (p > 0 &&
            fabsl(value - approximation) <= EPS * value) {

            *numerator = p;
            *denominator = q;

            return 1;
        }

        p0 = p1;
        p1 = p;

        q0 = q1;
        q1 = q;

        long double fractional_part = x - integer_part;

        if (fractional_part == 0.0L) {
            break;
        }

        x = 1.0L / fractional_part;
    }

    return 0;
}