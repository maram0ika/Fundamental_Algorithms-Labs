/*Реализуйте функцию с переменным числом аргументов, вычисляющую сумму
переданных целых неотрицательных чисел в заданной системе счисления с
основанием [2..36]. Параметрами функции являются основание системы счисления, в
которой производится суммирование, количество переданных чисел, строковые
представления чисел в заданной системе счисления. Десятичное представление
переданных чисел может быть слишком велико и не поместиться во встроенные типы
данных; для решения возникшей проблемы также реализуйте функцию «сложения в
столбик» двух чисел в заданной системе счисления, для её использования при
реализации основной функции. Результирующее число не должно содержать ведущих
нулей. Продемонстрируйте работу функции.*/

#include <stdio.h>
#include <limits.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>


typedef enum FuncSatus {
    STATUS_OK,
    STATUS_INVALID_VALUE,
    STATUS_MEMORY_ERROR
} FuncStatus;

FuncStatus add(const char *a, const char *b, unsigned int base, char **result);
int char_to_digit(char c);
char digit_to_char(int digit);
FuncStatus func(char **result, int count, const unsigned int base, ...);


int main(void) {

    char *result = NULL;

    FuncStatus status = func(&result, 3, 16,
                             (const char *)"FF",
                             (const char *)"A1",
                             (const char *)"10");

    if (status == STATUS_OK) {
        printf("Result: %s\n", result);
        free(result);
    } else {
        printf("Error: %d\n", status);
    }

    return 0;
}

FuncStatus func(char **result, int count, const unsigned int base, ...) {

    if (result == NULL) {
        return STATUS_INVALID_VALUE;
    }

    *result = NULL;

    if (base < 2 || base > 36 || count <= 0) {
        return STATUS_INVALID_VALUE;
    }

    char *buffer_result = calloc(2, sizeof(char));

    if (buffer_result == NULL) {
        return STATUS_MEMORY_ERROR;
    }

    buffer_result[0] = '0';

    va_list values;
    va_start(values, base);

    for (int i = 0; i < count; i++) {

        const char *value = va_arg(values, const char *);

        char *temp = NULL;

        FuncStatus status = add(buffer_result, value, base, &temp);

        if (status != STATUS_OK) {
            free(buffer_result);
            va_end(values);
            return status;
        }

        free(buffer_result);
        buffer_result = temp;
    }

    va_end(values);

    *result = buffer_result;

    return STATUS_OK;

}





FuncStatus add(const char *a, const char *b, unsigned int base, char **result) {

    if (a == NULL || b == NULL || result == NULL ||
        base < 2 || base > 36) {
        return STATUS_INVALID_VALUE;
    }

    *result = NULL;

    size_t size_a = strlen(a);
    size_t size_b = strlen(b);

    if (size_a == 0 || size_b == 0) {
        return STATUS_INVALID_VALUE;
    }

    size_t size_max = size_a >= size_b ? size_a : size_b;

    char *buffer_result = calloc(size_max + 2, sizeof(char));

    if (buffer_result == NULL) {
        return STATUS_MEMORY_ERROR;
    }

    int carry = 0;

    for (size_t i = 0; i < size_max; i++) {

        int digit_a = i < size_a ? char_to_digit(a[size_a - i - 1]) : 0;
        int digit_b = i < size_b ? char_to_digit(b[size_b - i - 1]) : 0;

        if (digit_a >= (int)base || digit_b >= (int)base) {

            free(buffer_result);
            return STATUS_INVALID_VALUE;
        }

        int sum = digit_a + digit_b + carry;

        buffer_result[size_max - i] = digit_to_char(sum % base);

        carry = sum / base;
    }

    buffer_result[0] = digit_to_char(carry);

    size_t start = 0;

    while (buffer_result[start] == '0' && start < size_max) {
        start++;
    }

    memmove(buffer_result, buffer_result + start, size_max + 2 - start); //Функция memmove() сдвигает содержимое строки влево

    *result = buffer_result;

    return STATUS_OK;
}

int char_to_digit(char c) {

    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 10;
    }
    return -1;
}

char digit_to_char(int digit) {

    if (digit < 10) {
        return '0' + digit;
    }
    return 'A' + digit - 10;
}