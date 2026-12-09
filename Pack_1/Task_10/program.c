#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stddef.h>
#include <ctype.h>

typedef enum ParseIntStatus {
    PARSE_INT_NULL,
    PARSE_INT_INVALID_VALUE,
    PARSE_INT_OK
} ParseIntStatus;


typedef enum DecimalConversionStatus {
    DECIMAL_CONVERSION_NULL,
    DECIMAL_CONVERSION_INVALID_VALUE,
    DECIMAL_CONVERSION_OVERFLOW,
    DECIMAL_CONVERSION_OK
} DecimalConversionStatus;


typedef enum ToBaseStatus {
    TO_BASE_ERROR,
    TO_BASE_OK
} ToBaseStatus;


typedef enum ReadLineStatus {
    READ_LINE_OK,
    READ_LINE_EOF,
    READ_LINE_NULL,
    READ_LINE_MEMORY_ERROR,
    READ_LINE_FILE_ERROR
} ReadLineStatus;



ParseIntStatus parse_int(const char *value, int *result);
DecimalConversionStatus decimal_conversion_func(
    const int base,
    const char *value,
    long long *result
);
ToBaseStatus to_base(long long number, int base, char **result);
ReadLineStatus read_line(FILE *file, char **line);


int main(void) {


    char *str_base = NULL;

    ReadLineStatus read_status = read_line(stdin, &str_base);

    if (read_status != READ_LINE_OK) {
        printf("Input error!\n");
        return 1;
    }

    int base;

    ParseIntStatus base_status = parse_int(str_base, &base);

    free(str_base);

    if (base_status != PARSE_INT_OK || base < 2 || base > 36) {
        printf("Invalid base!\n");
        return 1;
    }


    long long sum = 0;
    long long max_number = 0;

    unsigned long long max_abs = 0;

    int has_numbers = 0;


    while (1) {

        char *value = NULL;

        read_status = read_line(stdin, &value);

        if (read_status == READ_LINE_EOF) {
            printf("Unexpected end of input!\n");
            return 1;
        }

        if (read_status != READ_LINE_OK) {
            printf("Input error!\n");
            return 1;
        }


        if (strcmp(value, "Stop") == 0) {
            free(value);
            break;
        }

        long long num;

        DecimalConversionStatus num_status = decimal_conversion_func(base, value, &num);

        free(value);

        if (num_status != DECIMAL_CONVERSION_OK) {
            printf("Invalid number or overflow!\n");
            return 1;
        }

        if ((num > 0 && sum > LLONG_MAX - num) ||
            (num < 0 && sum < LLONG_MIN - num)) {

            printf("Sum overflow!\n");
            return 1;
        }

        sum += num;


        unsigned long long abs_num = num < 0
            ? 0ULL - (unsigned long long)num
            : (unsigned long long)num;

        if (!has_numbers || abs_num > max_abs) {

            max_abs = abs_num;
            max_number = num;
        }

        has_numbers = 1;
    }


    if (!has_numbers) {
        printf("No numbers entered!\n");
        return 1;
    }



    printf("\nResults:\n");
    printf("Sum: %lld\n", sum);
    printf("Maximum by absolute value: %lld\n", max_number);


    for (int i = 9; i <= 36; i += 9) {

        char *sum_result = NULL;
        char *max_result = NULL;

        ToBaseStatus status_sum = to_base(sum, i, &sum_result);

        if (status_sum != TO_BASE_OK) {
            printf("Conversion error!\n");
            free(sum_result);
            return 1;
        }

        ToBaseStatus status_max = to_base(max_number, i, &max_result);
        if (status_max != TO_BASE_OK) {
            printf("Conversion error!\n");
            free(sum_result);
            free(max_result);
            return 1;
        }


        printf("\nBase %d:\n", i);
        printf("Sum: %s\n", sum_result);
        printf("Maximum: %s\n", max_result);

        free(sum_result);
        free(max_result);
    }

    return 0;
}




ParseIntStatus parse_int(const char *value, int *result) {

    if (value == NULL || result == NULL) {
        return PARSE_INT_NULL;
    }

    char *end;

    if (strlen(value) > 10) {
        return PARSE_INT_INVALID_VALUE;
    }

    long long_result = strtol(value, &end, 10);

    if (end == value || *end != '\0') {
        return PARSE_INT_INVALID_VALUE;
    }

    if (long_result > INT_MAX ||
        long_result < INT_MIN) {

        return PARSE_INT_INVALID_VALUE;
    }

    *result = (int)long_result;

    return PARSE_INT_OK;
}




int char_to_digit(char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    }
    return -1;
}




DecimalConversionStatus decimal_conversion_func(
    const int base,
    const char *value,
    long long *result
) {

    if (value == NULL || result == NULL) {
        return DECIMAL_CONVERSION_NULL;
    }

    if (base < 2 || base > 36 || value[0] == '\0') {
        return DECIMAL_CONVERSION_INVALID_VALUE;
    }


    int negative = 0;
    size_t start = 0;

    if (value[0] == '-') {
        negative = 1;
        start = 1;
    }

    if (value[start] == '\0') {
        return DECIMAL_CONVERSION_INVALID_VALUE;
    }


    unsigned long long limit = negative
        ? (unsigned long long)LLONG_MAX + 1ULL
        : (unsigned long long)LLONG_MAX;

    unsigned long long buffer_result = 0;


    for (size_t i = start; value[i] != '\0'; i++) {

        int digit = char_to_digit(value[i]);

        if (digit < 0 || digit >= base) {
            return DECIMAL_CONVERSION_INVALID_VALUE;
        }


        if (buffer_result > (limit - digit) / base) {
            return DECIMAL_CONVERSION_OVERFLOW;
        }


        // черезАлгоритм Горнера

        buffer_result = buffer_result * base + digit;
    }


    if (negative) {

        if (buffer_result == (unsigned long long)LLONG_MAX + 1ULL) {
            *result = LLONG_MIN;
        } else {
            *result = -(long long)buffer_result;
        }

    } else {

        *result = (long long)buffer_result;
    }

    return DECIMAL_CONVERSION_OK;
}




ToBaseStatus to_base(long long number, int base, char **result) {

    if (result == NULL || base < 2 || base > 36) {
        return TO_BASE_ERROR;
    }

    *result = NULL;


    const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    int negative = number < 0;

    unsigned long long value = negative
        ? 0ULL - (unsigned long long)number
        : (unsigned long long)number;


    // Определяем необходимый размер строки

    size_t digits_count = 0;

    unsigned long long temp = value;

    do {
        digits_count++;
        temp /= base;
    } while (temp > 0);


    size_t required = digits_count + 1;

    if (negative) {
        required++;
    }

    char *buffer_result = malloc(required);

    if (buffer_result == NULL) {
        return TO_BASE_ERROR;
    }


    // Получаем остатки от деления

    size_t i = 0;

    do {

        buffer_result[i++] = digits[value % base];

        value /= base;

    } while (value > 0);


    if (negative) {
        buffer_result[i++] = '-';
    }

    buffer_result[i] = '\0';


    // Разворачиваем строку

    size_t left = 0;
    size_t right = i - 1;

    while (left < right) {

        char temp = buffer_result[left];

        buffer_result[left] = buffer_result[right];
        buffer_result[right] = temp;

        left++;
        right--;
    }


    *result = buffer_result;

    return TO_BASE_OK;
}




ReadLineStatus read_line(FILE *file, char **line) {

    if (file == NULL || line == NULL) {
        return READ_LINE_NULL;
    }

    *line = NULL;
    int c = fgetc(file);

    while (c != EOF && isspace((unsigned char)c)) {
        c = fgetc(file);
    }

    if (c == EOF) {

        if (ferror(file)) {
            return READ_LINE_FILE_ERROR;
        }

        return READ_LINE_EOF;
    }


    size_t capacity = 16;
    size_t size = 0;

    char *buffer_line = malloc(capacity);

    if (buffer_line == NULL) {
        return READ_LINE_MEMORY_ERROR;
    }

    while (c != EOF && c != '\n' && c != ';') {

        if (size + 1 >= capacity) {

            if (capacity > (size_t)-1 / 2) {
                free(buffer_line);
                return READ_LINE_MEMORY_ERROR;
            }

            size_t new_capacity = capacity * 2;

            char *temp = realloc(buffer_line, new_capacity);

            if (temp == NULL) {
                free(buffer_line);
                return READ_LINE_MEMORY_ERROR;
            }

            buffer_line = temp;
            capacity = new_capacity;
        }


        buffer_line[size++] = (char)c;

        c = fgetc(file);
    }


    if (c == EOF && ferror(file)) {
        free(buffer_line);
        return READ_LINE_FILE_ERROR;
    }

    while (size > 0 && isspace((unsigned char)buffer_line[size - 1])) {
        size--;
    }


    buffer_line[size] = '\0';

    *line = buffer_line;

    return READ_LINE_OK;
}