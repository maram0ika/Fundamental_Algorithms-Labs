#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>


typedef enum GetLexStatus {
    GET_LEX_OK,
    GET_LEX_NULL,
    GET_LEX_EOF,
    GET_LEX_MEMORY_ERROR,
    GET_LEX_FILE_ERROR
} GetLexStatus;


typedef enum LexArrStatus {
    LEX_ARR_OK,
    LEX_ARR_NULL,
    LEX_ARR_MEMORY_ERROR,
    LEX_ARR_FILE_ERROR,
    LEX_ARR_OVERFLOW
} LexArrStatus;

LexArrStatus get_arr_lex(FILE *file, int *size, char ***arr);
GetLexStatus get_lex(FILE *file, char **result);

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Invalid count of arguments!\n");
        return 1;
    }

    if (!strcmp(argv[1], argv[2])) {
        printf("Error1\n");
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error2\n");
        return 1;
    }

    int size;
    char **arr = NULL;

    LexArrStatus status = get_arr_lex(input_file, &size, arr);

    fclose(input_file);
    if (status != LEX_ARR_OK) {
        printf("Error3\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error4\n");
        return 1;
    }

    for (int i = 0; i < size; i ++) {

        char popka[35] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";

        int negative = 0;
        int base = 2;

        for (int j = 2; j < 36; j ++) {
            if (strchr(arr[i], popka[j]) != NULL) {
                
            }
        }

    }




    return 0;
}

GetLexStatus get_lex(FILE *file, char **result) {
    if (file == NULL || result == NULL) {
        return GET_LEX_NULL;
    }

    *result = NULL;

    int c;

    do {
        c = fgetc(file);
    } while (c != EOF && isspace(c));

    if (c == EOF) {
        if (ferror(file)) {
            return GET_LEX_FILE_ERROR;
        }

        return GET_LEX_EOF;
    }

    size_t size = 0;
    size_t capacity = 16;

    char *buffer = malloc(capacity);

    if (buffer == NULL) {
        return GET_LEX_MEMORY_ERROR;
    }

    while (c != EOF && !isspace(c)) {

        if (size == capacity - 1) {

            if (capacity > SIZE_MAX / 2) {
                free(buffer);
                return GET_LEX_MEMORY_ERROR;
            }

            capacity *= 2;

            char *tmp = realloc(buffer, capacity);

            if (tmp == NULL) {
                free(buffer);
                return GET_LEX_MEMORY_ERROR;
            }

            buffer = tmp;
        }

        buffer[size] = (char)c;
        size++;

        c = fgetc(file);
    }

    if (ferror(file)) {
        free(buffer);
        return GET_LEX_FILE_ERROR;
    }

    buffer[size] = '\0';

    *result = buffer;

    return GET_LEX_OK;
}
//указатель на указатель на указатель на указатель на указатель на указатель на указтель 
LexArrStatus get_arr_lex(FILE *file, int *size, char ***arr) {
    if (file == NULL || size == NULL || arr == NULL) {
        return LEX_ARR_NULL;
    }

    *size = 0;
    *arr = NULL;

    int count = 0;
    size_t capacity = 16;

    char **buffer = malloc(capacity * sizeof(*buffer));

    if (buffer == NULL) {
        return LEX_ARR_MEMORY_ERROR;
    }

    LexArrStatus status = LEX_ARR_OK;

    while (1) {
        char *lex = NULL;

        GetLexStatus lex_status = get_lex(file, &lex);

        if (lex_status == GET_LEX_EOF) {
            break;
        }

        if (lex_status != GET_LEX_OK) {
            status = lex_status == GET_LEX_MEMORY_ERROR
                ? LEX_ARR_MEMORY_ERROR
                : LEX_ARR_FILE_ERROR;
            break;
        }

        if ((size_t)count == capacity) {

            capacity *= 2;

            char **tmp = realloc(
                buffer, capacity * sizeof(*buffer)
            );

            if (tmp == NULL) {
                free(lex);
                status = LEX_ARR_MEMORY_ERROR;
                break;
            }

            buffer = tmp;
        }

        buffer[count] = lex;
        count++;
    }

    if (status != LEX_ARR_OK) {
        for (int i = 0; i < count; i++) {
            free(buffer[i]);
        }

        free(buffer);
        return status;
    }

    *arr = buffer;
    *size = count;

    return LEX_ARR_OK;
}

int print_base4(FILE *file, unsigned int num) {
    if (file == NULL) {
        return 1;
    }

    char buffer[sizeof(num) * CHAR_BIT];
    int i = 0;

    do {
        buffer[i++] = '0' + (num & 3);
        num >>= 2;
    } while (num != 0);

    while (i > 0) {
        if (fputc(buffer[--i], file) == EOF) {
            return 1;
        }
    }

    return 0;
}