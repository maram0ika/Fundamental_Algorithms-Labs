//Рациональное число имеет конечное представление в системе счисления с основанием b 
//тогда и только тогда, когда все простые множители его несократимого знаменателя входят в разложение основания b.


//цепные дроби
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>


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


NigthFoxStatus night_fox(const int base, int count, Result **result, ...)  {

    va_list values;
    va_start(values, result);

    if (base < 2 || base > 36 || count <= 0 || result == NULL) {
        return NIGNT_FOX_INVALID_VALUE;
    }   

    Result *buffer_result = {0};
    size_t size_result = 0;

    for (int i = 0; i < count; i++) {
        long double value = va_arg(values, long double);

        if (value >= 1.0 ||  value <= 0.0) {
            va_end(values);
            return NIGNT_FOX_INVALID_VALUE;
        }

        Result *temp = realloc(buffer_result, (size_result + 1) * sizeof(*buffer_result)); 
        if (temp == NULL) {
            free(buffer_result);
            va_end(values);
            return NIGHT_FOX_MEMORY_ERROR;
        }

        buffer_result = temp;
        buffer_result[size_result] = (Result){
                    .value = value,
                    .flag = 0};



        //получаем числитель и знаменатель
        char str_value[25];

        snprintf(str_value, sizeof(str_value), "%.18Lf", value);

        long long numerator = 0;
        long long denominator = 1;

        for( int i = 2; i < strlen(str_value); i ++) {

            char c = str_value[i];

            numerator *= 10;
            numerator += c - '0';

            denominator *= 10;
        }
        

        //nod
        long NOD;

        long long numerator1 = numerator;
        long long denominator1 = denominator;

        //алгоритм евклида
        while (denominator1 % numerator1 != 0) {
            long long a = denominator1 % numerator1;
            denominator1 = numerator1;
            numerator1 = a;
        }

        NOD = numerator1;

        numerator /= NOD;
        denominator /= NOD;

        buffer_result[size_result].flag = 0;

        //все простые делители знаметеля - делители основания (конечно)
        for (long long i = 2; i <= denominator; i++) {
            if (denominator % i == 0 &&
                is_prime(i) == PRIME &&
                base % i != 0) {
                buffer_result[size_result].flag = 1;
                break;
            }
        }
    size_result ++;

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