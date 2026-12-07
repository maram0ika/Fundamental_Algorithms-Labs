#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

typedef enum CheckFlagStatus {
    CHECK_FLAG_NULL,
    CHECK_FLAG_INVALID_VALUE,
    CHECK_FLAG_OKS_TWO,
    CHECK_FLAG_OKS_THREE,
} CheckFlagStatus;

CheckFlagStatus check_flag(const char *flag, char *libra);

int main(int argc, char *argv[]) {

    if (argc != 3 && argc != 4) {
        printf("Invalid count of argumets!\n");\
        return 1;
    }

    char libra;

    CheckFlagStatus flag_status = check_flag(argv[1], &libra);

    char *input_path = NULL;
    char *output_path = NULL;

    int output_path_allocated = 0;

    if (argc == 3) {

        if (flag_status != CHECK_FLAG_OKS_TWO) {
            printf("Invalid value of flag!\n");
            return 1;
        }

        input_path = argv[2];

        //возвращает индекс последнего слеша. strchr - первого
        char *slash = strrchr(input_path, '/'); //
    
            if (slash == NULL) {

                // input.txt -> out_input.txt

                size_t size =
                    strlen("out_") +
                    strlen(input_path) +
                    1;

                output_path = malloc(size);

                if (output_path == NULL) {
                    printf("Memory error!\n");
                    return 1;
                }

                snprintf(
                    output_path,
                    size,
                    "out_%s",
                    input_path
                );

            } else {

                // /home/sophia/input.txt
                // ->
                // /home/sophia/out_input.txt

                size_t directory_len =
                    slash - input_path + 1;

                char *file_name = slash + 1;

                size_t size =
                    directory_len +
                    strlen("out_") +
                    strlen(file_name) +
                    1;

                output_path = malloc(size);

                if (output_path == NULL) {
                    printf("Memory error!\n");
                    return 1;
                }

                //directory_len байт из input_path в output_path.
                memcpy(
                    output_path,
                    input_path,
                    directory_len
                );

                output_path[directory_len] = '\0';

                strcat(output_path, "out_");
                strcat(output_path, file_name);

            }

            output_path_allocated = 1;

    } else if (argc == 4) {

        if (flag_status != CHECK_FLAG_OKS_THREE) {
            printf("Invalid value of flag!\n");
            return 1;
        }

        input_path = argv[2];
        output_path = argv[3];

    } else {

        printf("Invalid count of arguments!\n");
        return 1;
    }


    FILE *input_file = fopen(input_path, "r");
    FILE *output_file = fopen(output_path, "w");

    if (input_file == NULL || output_file == NULL ) {
        return 1;
    }

    switch (libra) {
        case 'd': {
            int c;
            while ((c = fgetc(input_file)) != EOF) {

                if (!isdigit((unsigned char)c)) {

                    if (fputc(c, output_file) == EOF) {
                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }
                }
            }

            if (ferror(input_file)) {
                printf("Read error!\n");

                fclose(input_file);
                fclose(output_file);

                if (output_path_allocated) {
                    free(output_path);
                }

                return 1;
            }

            break;
        }

        case 'i': {
            int c;
            int count_letters = 0;
            int has_symbols = 0;

            while ((c = fgetc(input_file)) != EOF) {

                if (c == '\n') {

                    if (fprintf(output_file, "%d\n", count_letters) < 0) {
                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }

                    count_letters = 0;
                    has_symbols = 0;

                    continue;
                }

                has_symbols = 1;

                if ((c >= 'A' && c <= 'Z') ||
                    (c >= 'a' && c <= 'z')) {

                    count_letters++;
                }
            }

            if (has_symbols) {
                if (fprintf(output_file, "%d\n", count_letters) < 0) {
                    printf("Write error!\n");

                    fclose(input_file);
                    fclose(output_file);

                    if (output_path_allocated) {
                        free(output_path);
                    }

                    return 1;
                }
            }

            if (ferror(input_file)) {
                printf("Read error!\n");

                fclose(input_file);
                fclose(output_file);

                if (output_path_allocated) {
                    free(output_path);
                }

                return 1;
            }

            break;
        }
        case 's': {
            int c;
            int count_special = 0;
            int has_symbols = 0;

            while ((c = fgetc(input_file)) != EOF) {

                if (c == '\n') {

                    if (fprintf(output_file, "%d\n", count_special) < 0) {
                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }

                    count_special = 0;
                    has_symbols = 0;

                    continue;
                }

                has_symbols = 1;

                int is_latin_letter =
                    (c >= 'A' && c <= 'Z') ||
                    (c >= 'a' && c <= 'z');

                int is_digit =
                    c >= '0' && c <= '9';

                if (!is_latin_letter &&
                    !is_digit &&
                    c != ' ') {

                    count_special++;
                }
            }

            if (has_symbols) {
                if (fprintf(output_file, "%d\n", count_special) < 0) {
                    printf("Write error!\n");

                    fclose(input_file);
                    fclose(output_file);

                    if (output_path_allocated) {
                        free(output_path);
                    }

                    return 1;
                }
            }

            if (ferror(input_file)) {
                printf("Read error!\n");

                fclose(input_file);
                fclose(output_file);

                if (output_path_allocated) {
                    free(output_path);
                }

                return 1;
            }

            break;
        }

        case 'a': {
            int c;

            while ((c = fgetc(input_file)) != EOF) {

                if (c == '\n') {

                    if (fputc(c, output_file) == EOF) {
                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }

                } else if (isdigit((unsigned char)c)) {

                    if (fputc(c, output_file) == EOF) {
                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }

                } else {

                    if (fprintf(
                            output_file,
                            "(%X)",
                            (unsigned char)c
                        ) < 0) {

                        printf("Write error!\n");

                        fclose(input_file);
                        fclose(output_file);

                        if (output_path_allocated) {
                            free(output_path);
                        }

                        return 1;
                    }
                }
            }

            if (ferror(input_file)) {
                printf("Read error!\n");

                fclose(input_file);
                fclose(output_file);

                if (output_path_allocated) {
                    free(output_path);
                }

                return 1;
            }

            break;
        }
    }


    return 0;
}

CheckFlagStatus check_flag(const char *flag, char *libra) {

    if (flag == NULL || libra == NULL) {
        return CHECK_FLAG_NULL;
    }

    size_t len = strlen(flag);

    if (len != 2 && len != 3) {
        return CHECK_FLAG_INVALID_VALUE;
    }

    if (flag[0] != '-' && flag[0] != '/') {
        return CHECK_FLAG_INVALID_VALUE;
    }

    if (len == 2) {

        if (flag[1] != 'd' &&
            flag[1] != 'i' &&
            flag[1] != 's' &&
            flag[1] != 'a') {

            return CHECK_FLAG_INVALID_VALUE;
        }

        *libra = flag[1];

        return CHECK_FLAG_OKS_TWO;
    }

    if (flag[1] != 'n') {
        return CHECK_FLAG_INVALID_VALUE;
    }

    if (flag[2] != 'd' &&
        flag[2] != 'i' &&
        flag[2] != 's' &&
        flag[2] != 'a') {

        return CHECK_FLAG_INVALID_VALUE;
    }

     *libra = flag[2];
    return CHECK_FLAG_OKS_THREE;
}