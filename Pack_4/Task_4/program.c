/*4*.​На вход приложению через аргументы командной строки подаётся путь к текстовому
файлу, содержащему последовательность строк, в каждой из которых записаны один
или несколько операторов над булевскими векторами с односимвольными именами из
множества {A, B, …, Z}, а также однострочные и многострочные комментарии.
Символом однострочного комментария является символ ‘%’, а символами
многострочного – символы ‘{‘ и ‘}’ (вложенность не допускается). Возможный вид
операторов (операция “:=” означает присваивание переменной слева результата
вычисления выражения справа):
1) A := B <op> C; <op> - бинарная поразрядная операция из списка:
●​ + (дизъюнкция);
●​ & (конъюнкция);
●​ -> (импликация);
●​ <- (обратная импликация);
●​ ~ (эквиваленция);
●​ <> (сложение по модулю 2);
●​ +> (коимпликация);
●​ ? (штрих Шеффера);
●​ ! (стрелка Пирса);
2) X := \W; - поразрядное отрицание;
3)​ read(D, base); - ввод значения в переменную D, входная строка репрезентирует
число в системе счисления с основанием base (в диапазоне [2..36]);
4)​ write(Q, base); - вывод значения из переменной Q в виде числа в системе
счисления с основанием base (в диапазоне [2..36]).
Разделителем между операторами является символ ‘;’. Сепарирующие символы
(пробелы, символы табуляций и символы переносов строк) могут присутствовать
произвольно, различий между прописными и строчными буквами нет, вложенные
комментарии допускаются, уровень вложенности произвольный.
При наличии в командной строке флага “/trace” , следующим после него аргументом
указывается путь к файлу трассировки, необходимо выводить в файл трассировки
подробную информацию о выполнении каждой инструкции из файла: значения
переменных до и после выполнения инструкции, информацию о произошедших
ошибках времени выполнения, о синтаксических и семантических ошибках в
инструкциях; при отсутствии флага аналогичный вывод выполняется в стандартный
поток вывода. Предоставьте текстовый файл с инструкциями для реализованного
интерпретатора и продемонстрируйте его работу. Обработайте ошибки времени
выполнения инструкций. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>
#include <stdint.h>

typedef struct Variable {
    unsigned int value;
    int initialized;
} Variable;

typedef enum GetInstructionStatus {
    GET_INSTRUCTION_OK,
    GET_INSTRUCTION_ERROR,
    GET_INSTRUCTION_EOF
} GetInstructionStatus;

typedef enum ParseInstructionStatus {
    INSTR_OR,
    INSTR_AND,
    INSTR_IMPL,
    INSTR_REVERSE_IMPL,
    INSTR_EQUIV,
    INSTR_XOR,
    INSTR_COIMPL,
    INSTR_NAND,
    INSTR_NOR,
    INSTR_NOT,
    INSTR_READ,
    INSTR_WRITE,
    INSTR_INVALID
} ParseInstructionStatus;



GetInstructionStatus get_instruction(FILE *file, char **result);
ParseInstructionStatus parse_instruction(const char *instruction);

int char_to_digit(char c);
char digit_to_char(unsigned int digit);



int main(int argc, char *argv[]) {

    if (argc != 2 &&
        !(argc == 4 && strcmp(argv[2], "/trace") == 0)) {

        printf("Invalid arguments!\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("File error!\n");
        return 1;
    }

    FILE *trace = stdout;

    if (argc == 4) {

        if (strcmp(argv[1], argv[3]) == 0) {
            fclose(file);
            printf("Input and trace files must be different!\n");
            return 1;
        }

        trace = fopen(argv[3], "w");

        if (trace == NULL) {
            fclose(file);
            printf("Trace file error!\n");
            return 1;
        }
    }

    Variable variables[26] = {0};

    char *instruction = NULL;

    int exit_code = 0;

    GetInstructionStatus get_instruction_status;

    while ((get_instruction_status =
            get_instruction(file, &instruction)) == GET_INSTRUCTION_OK) {

        ParseInstructionStatus parse_instruction_status =
            parse_instruction(instruction);

        const char *error = NULL;

        fprintf(trace, "\nInstruction: %s\n", instruction);

        fprintf(trace, "Before:\n");

        for (int i = 0; i < 26; i++) {

            if (variables[i].initialized) {
                fprintf(trace, "%c=%u ", 'A' + i, variables[i].value);
            } else {
                fprintf(trace, "%c=undefined ", 'A' + i);
            }
        }

        fprintf(trace, "\n");

        switch (parse_instruction_status) {

            // Бинарные логические операции
            case INSTR_OR:
            case INSTR_AND:
            case INSTR_IMPL:
            case INSTR_REVERSE_IMPL:
            case INSTR_EQUIV:
            case INSTR_XOR:
            case INSTR_COIMPL:
            case INSTR_NAND:
            case INSTR_NOR: {

                int index_result = instruction[0] - 'A';
                int index_a = instruction[3] - 'A';
                int index_b = instruction[strlen(instruction) - 1] - 'A';

                if (!variables[index_a].initialized ||
                    !variables[index_b].initialized) {

                    error = "Uninitialized variable";
                    break;
                }

                unsigned int a = variables[index_a].value;
                unsigned int b = variables[index_b].value;

                unsigned int result = 0;

                switch (parse_instruction_status) {

                    case INSTR_OR:
                        result = a | b;
                        break;

                    case INSTR_AND:
                        result = a & b;
                        break;

                    case INSTR_IMPL:
                        result = ~a | b;
                        break;

                    case INSTR_REVERSE_IMPL:
                        result = a | ~b;
                        break;

                    case INSTR_EQUIV:
                        result = ~(a ^ b);
                        break;

                    case INSTR_XOR:
                        result = a ^ b;
                        break;

                    case INSTR_COIMPL:
                        result = a & ~b;
                        break;

                    case INSTR_NAND:
                        result = ~(a & b);
                        break;

                    case INSTR_NOR:
                        result = ~(a | b);
                        break;

                    default:
                        break;
                }

                variables[index_result].value = result;
                variables[index_result].initialized = 1;

                break;
            }

            // Унарное отрицание
            case INSTR_NOT: {

                int index_result = instruction[0] - 'A';
                int index_a = instruction[4] - 'A';

                if (!variables[index_a].initialized) {

                    error = "Uninitialized variable";
                    break;
                }

                variables[index_result].value =
                    ~variables[index_a].value;

                variables[index_result].initialized = 1;

                break;
            }

            // READ(A,16)
            case INSTR_READ: {

                int index = instruction[5] - 'A';

                unsigned int base =
                    (unsigned int)strtoul(instruction + 7, NULL, 10);

                unsigned int value = 0;

                printf("Enter %c (base %u): ", 'A' + index, base);
                fflush(stdout);

                int c;

                // Пропуск начальных пробельных символов
                do {
                    c = getchar();
                } while (c != EOF && isspace(c));

                if (c == EOF) {
                    error = "Input error";
                    break;
                }

                while (c != EOF && !isspace(c)) {

                    int digit = char_to_digit((char)c);

                    if (error == NULL) {

                        if (digit < 0 || digit >= (int)base) {

                            error = "Invalid digit";

                        } else if (value > (UINT_MAX - (unsigned int)digit) / base) {

                            error = "Integer overflow";

                        } else {

                            value = value * base + digit;
                        }
                    }

                    c = getchar();
                }

                if (ferror(stdin)) {
                    error = "Input error";
                }

                if (error != NULL) {
                    break;
                }

                variables[index].value = value;
                variables[index].initialized = 1;

                break;
            }

            // WRITE(A,16)
            case INSTR_WRITE: {

                int index = instruction[6] - 'A';

                unsigned int base =
                    (unsigned int)strtoul(instruction + 8, NULL, 10);

                if (!variables[index].initialized) {

                    error = "Uninitialized variable";
                    break;
                }

                unsigned int value = variables[index].value;

                char buffer[sizeof(unsigned int) * CHAR_BIT + 1];

                size_t size = 0;

                do {

                    buffer[size++] = digit_to_char(value % base);
                    value /= base;

                } while (value != 0);

                printf("%c = ", 'A' + index);

                while (size > 0) {
                    putchar(buffer[--size]);
                }

                putchar('\n');

                if (fflush(stdout) == EOF) {
                    error = "Output error";
                }

                break;
            }

            // Некорректная инструкция
            case INSTR_INVALID:

                error = "Invalid instruction or base";
                break;
        }

        if (error != NULL) {

            fprintf(trace, "Error: %s\n", error);
            exit_code = 1;

        } else {

            fprintf(trace, "Status: OK\n");
        }

        if (error != NULL) {

            fprintf(trace, "Error: %s\n", error);
            exit_code = 1;

        } else {

            fprintf(trace, "Status: OK\n");
        }

        fprintf(trace, "After:\n");

        for (int i = 0; i < 26; i++) {

            if (variables[i].initialized) {
                fprintf(trace, "%c=%u ", 'A' + i, variables[i].value);
            } else {
                fprintf(trace, "%c=undefined ", 'A' + i);
            }
        }

        fprintf(trace, "\n\n");


        free(instruction);
        instruction = NULL;
    }

    if (get_instruction_status == GET_INSTRUCTION_ERROR) {

        fprintf(trace, "Error: Cannot read instruction\n");
        exit_code = 1;
    }

    free(instruction);
    fclose(file);

    if (fflush(trace) == EOF || ferror(trace)) {
        exit_code = 1;
    }

    if (trace != stdout && fclose(trace) == EOF) {
        exit_code = 1;
    }

    return exit_code;
}

GetInstructionStatus get_instruction(FILE *file, char **result) {

    if (file == NULL || result == NULL) {
        return GET_INSTRUCTION_ERROR;
    }

    *result = NULL;

    size_t size = 0;
    size_t capacity = 16;

    char *buffer_result = malloc(capacity);

    if (buffer_result == NULL) {
        return GET_INSTRUCTION_ERROR;
    }

    size_t comment_depth = 0;
    int c;

    while ((c = fgetc(file)) != EOF) {

        // Многострочные комментарии
        if (comment_depth > 0) {

            if (c == '{') {
                comment_depth++;
            } else if (c == '}') {
                comment_depth--;
            }
            continue;
        }

        if (c == '{') {
            comment_depth = 1;
            continue;
        }

        if (c == '}') {
            free(buffer_result);
            return GET_INSTRUCTION_ERROR;
        }

        // Однострочные комментарии
        if (c == '%') {
            while ((c = fgetc(file)) != '\n' && c != EOF) {}
            continue;
        }

        // Пропуск пробельных символов
        if (isspace(c)) {
            continue;
        }

        // Конец инструкции
        if (c == ';') {

            buffer_result[size] = '\0';
            *result = buffer_result;

            return GET_INSTRUCTION_OK;
        }

        /////////////////
        if (size + 1 >= capacity) {

            if (capacity > SIZE_MAX / 2) {
                free(buffer_result);
                return GET_INSTRUCTION_ERROR;
            }

            capacity *= 2;

            char *temp = realloc(buffer_result, capacity);

            if (temp == NULL) {
                free(buffer_result);
                return GET_INSTRUCTION_ERROR;
            }

            buffer_result = temp;
        }

        buffer_result[size++] = (char)toupper(c);
    }

    free(buffer_result);

    if (ferror(file) || comment_depth != 0 || size != 0) {
        return GET_INSTRUCTION_ERROR;
    }

    return GET_INSTRUCTION_EOF;
}


ParseInstructionStatus parse_instruction(const char *instruction) {

    if (instruction == NULL) {
        return INSTR_INVALID;
    }

    size_t size = strlen(instruction);

    // READ и WRITE
    if (strncmp(instruction, "READ(", 5) == 0 ||
        strncmp(instruction, "WRITE(", 6) == 0) {

        int is_read = instruction[0] == 'R';

        size_t i = is_read ? 5 : 6;

   
        if (instruction[i] < 'A' || instruction[i] > 'Z') {
            return INSTR_INVALID;
        }

        i++;

        if (instruction[i++] != ',') {
            return INSTR_INVALID;
        }

        if (!isdigit((unsigned char)instruction[i])) {
            return INSTR_INVALID;
        }

        unsigned int base = 0;

        while (isdigit((unsigned char)instruction[i])) {

            base = base * 10 + (instruction[i] - '0');

            if (base > 36) {
                return INSTR_INVALID;
            }

            i++;
        }

        if (base < 2) {
            return INSTR_INVALID;
        }

        if (instruction[i] != ')' || instruction[i + 1] != '\0') {
            return INSTR_INVALID;
        }

        return is_read ? INSTR_READ : INSTR_WRITE;
    }

    //  инструкция присваивания
    if (size < 5 || size > 7) {
        return INSTR_INVALID;
    }

    if (instruction[0] < 'A' || instruction[0] > 'Z') {
        return INSTR_INVALID;
    }

    if (instruction[1] != ':' || instruction[2] != '=') {
        return INSTR_INVALID;
    }

    if (size == 5) {

        if (instruction[3] == '\\' &&
            instruction[4] >= 'A' && instruction[4] <= 'Z') {

            return INSTR_NOT;
        }

        return INSTR_INVALID;
    }
    if (instruction[3] < 'A' || instruction[3] > 'Z') {
        return INSTR_INVALID;
    }

    if (instruction[size - 1] < 'A' ||
        instruction[size - 1] > 'Z') {

        return INSTR_INVALID;
    }

    // Односимвольные бинарные операции
    if (size == 6) {

        switch (instruction[4]) {

            case '+': return INSTR_OR;
            case '&': return INSTR_AND;
            case '~': return INSTR_EQUIV;
            case '?': return INSTR_NAND;
            case '!': return INSTR_NOR;

            default: return INSTR_INVALID;
        }
    }

    // Двухсимвольные бинарные операции
    if (size == 7) {

        if (strncmp(instruction + 4, "->", 2) == 0) {
            return INSTR_IMPL;
        }

        if (strncmp(instruction + 4, "<-", 2) == 0) {
            return INSTR_REVERSE_IMPL;
        }

        if (strncmp(instruction + 4, "<>", 2) == 0) {
            return INSTR_XOR;
        }

        if (strncmp(instruction + 4, "+>", 2) == 0) {
            return INSTR_COIMPL;
        }
    }

    return INSTR_INVALID;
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

char digit_to_char(unsigned int digit) {

    if (digit < 10) {
        return '0' + digit;
    }
    return 'A' + digit - 10;
}
