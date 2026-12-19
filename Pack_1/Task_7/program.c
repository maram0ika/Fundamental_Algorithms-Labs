#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>


typedef enum ParseFlagStatus {
    FLAG_INVALID_VALUE,
    FLAG_R,
    FLAG_A
} ParseFlagStatus;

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

ParseFlagStatus parse_flag(const char *flag); 
int print_base4(FILE *file, unsigned int num);
LexArrStatus get_arr_lex(FILE *file, int *size, char ***arr);
GetLexStatus get_lex(FILE *file, char **result);

int main(int argc, char *argv[]) {

    if (argc < 4) {
        printf("Error1\n");
        return 1;
    }

    ParseFlagStatus flag_status = parse_flag(argv[1]);
    
    switch (flag_status) {
        case FLAG_INVALID_VALUE:
            printf("Error2\n");
            return 1;

        case FLAG_R: {
            if (argc != 5) {
                printf("Error3\n");
                return 1;
            }

            if (!strcmp(argv[2], argv[3]) ||
                !strcmp(argv[2], argv[4]) ||
                !strcmp(argv[4], argv[3])) {
                printf("Error4\n");
                return 1;
            }


            FILE *file1 = fopen(argv[2], "r");
            FILE *file2 = fopen(argv[3], "r");

            if (file1 == NULL || file2 == NULL) {
                if (file1 != NULL)
                    fclose(file1);

                if (file2 != NULL)
                    fclose(file2);

                printf("Error5\n");
                return 1;
            }

            char **arr1 = NULL;
            char **arr2 = NULL;

            int size1 = 0;
            int size2 = 0;

            LexArrStatus status1 = get_arr_lex(file1, &size1, &arr1);
            LexArrStatus status2 = get_arr_lex(file2, &size2, &arr2);

            fclose(file1);
            fclose(file2);

            int error = 0;

            if (status1 != LEX_ARR_OK || status2 != LEX_ARR_OK) {
                printf("Error6\n");
                error = 1;
            }

            FILE *file3 = NULL;

            if (!error) {
                file3 = fopen(argv[4], "w");

                if (file3 == NULL) {
                    printf("Error7\n");
                    error = 1;
                }
            }


            if (!error) {
                int max_size = size1 > size2 ? size1 : size2;
                int first = 1;

                for (int i = 0; i < max_size; i++) {

                    if (i < size1) {
                        if (fprintf(file3, "%s%s",
                                    first ? "" : " ", arr1[i]) < 0) {
                            error = 1;
                            break;
                        }

                        first = 0;
                    }

                    if (i < size2) {
                        if (fprintf(file3, "%s%s",
                                    first ? "" : " ", arr2[i]) < 0) {
                            error = 1;
                            break;
                        }

                        first = 0;
                    }
                }
            }

            if (file3 != NULL && fclose(file3) == EOF) {
                error = 1;
            }

            for (int i = 0; i < size1; i++) {
                free(arr1[i]);
            }

            free(arr1);

            for (int i = 0; i < size2; i++) {
                free(arr2[i]);
            }

            free(arr2);

            if (error) {
                return 1;
            }

            break;
        }

        case FLAG_A: {
            if (argc != 4) {
                printf("Error8\n");
                return 1;
            }

            if (!strcmp(argv[2], argv[3])) {
                printf("Error9\n");
                return 1;
            }

            FILE *file1 = fopen(argv[2], "r");

            if (file1 == NULL) {
                printf("Error10\n");
                return 1;
            }

            char **arr = NULL;
            int size = 0;

            LexArrStatus status = get_arr_lex(file1, &size, &arr);

            fclose(file1);

            if (status != LEX_ARR_OK) {
                printf("Error11\n");
                return 1;
            }


            FILE *file2 = fopen(argv[3], "w");

            if (file2 == NULL) {
                for (int i = 0; i < size; i++) {
                    free(arr[i]);
                }

                free(arr);

                printf("Error12\n");
                return 1;
            }

            int error = 0;

            for (int i = 0; i < size && !error; i++) {
                int index = i + 1;

                if (i != 0) {
                    if (fputc(' ', file2) == EOF) {
                        error = 1;
                        break;
                    }
                }


                for (size_t j = 0; arr[i][j] != '\0'; j++) {
                    unsigned char c = (unsigned char)arr[i][j];

                    if (index % 10 == 0) {
                        c = (unsigned char)tolower(c);

                        if (print_base4(file2, c) != 0) {
                            error = 1;
                            break;
                        }
                    }

                    else if (index % 2 == 0) {
                        if (fputc(tolower(c), file2) == EOF) {
                            error = 1;
                            break;
                        }
                    }

                    else if (index % 5 == 0) {
                        if (fprintf(file2, "%o", (unsigned int)c) < 0) {
                            error = 1;
                            break;
                        }
                    }

                    else {
                        if (fputc(c, file2) == EOF) {
                            error = 1;
                            break;
                        }
                    }
                }
            }

            if (fclose(file2) == EOF) {
                error = 1;
            }

            // Освобождаем память
            for (int i = 0; i < size; i++) {
                free(arr[i]);
            }

            free(arr);

            if (error) {
                printf("Error13\n");
                return 1;
            }

            break;
        }
        
    }




    return 0;
}

ParseFlagStatus parse_flag(const char *flag) {
    if (flag == NULL) {
        return FLAG_INVALID_VALUE;
    }

    if (strlen(flag) != 2) {
        return FLAG_INVALID_VALUE;
    }

    if (flag[0] != '/' && flag[0] != '-') {
        return FLAG_INVALID_VALUE;
    }

    if (flag[1] == 'a') {
        return FLAG_A;
    }

    if (flag[1] == 'r') {
        return FLAG_R;
    }

    return FLAG_INVALID_VALUE;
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