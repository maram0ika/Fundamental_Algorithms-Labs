#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef enum DecimalConversionStatus {
    DECIMAL_CONVERSION_NULL,
    DECIMAL_CONVERSION_INVALID_VALUE,
    DECIMAL_CONVERSION_OVERFLOW,
    DECIMAL_CONVERSION_OK
} DecimalConversionStatus;

typedef enum ReadLineStatus {
    READ_LINE_OK,
    READ_LINE_EOF,
    READ_LINE_NULL,
    READ_LINE_MEMORY_ERROR,
    READ_LINE_FILE_ERROR
} ReadLineStatus;

ReadLineStatus read_line(FILE *file, char **line);
DecimalConversionStatus decimal_conversion_func(
    const int base,
    const char *value,
    long long *result
);
int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Invalid count of arguments!\n");
        return 1;
    }
    return 0;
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