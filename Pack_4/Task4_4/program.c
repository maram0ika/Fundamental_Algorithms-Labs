#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <stdbool.h>

#define VAR_COUNT 26
#define START_CAPACITY 64
#define MIN_BASE 2u
#define MAX_BASE 36u

#define IS_VAR(c) ((c) >= 'a' && (c) <= 'z')
#define VAR_INDEX(c) ((size_t)((c) - 'a'))

#define TRACE_SEPARATOR "----------------------------------------\n"


typedef enum ReadInstructionStatus {
    READ_INSTRUCTION_OK,
    READ_INSTRUCTION_EOF,
    READ_INSTRUCTION_NULL,
    READ_INSTRUCTION_MEMORY_ERROR,
    READ_INSTRUCTION_FILE_ERROR,
    READ_INSTRUCTION_UNCLOSED_COMMENT,
    READ_INSTRUCTION_INVALID_COMMENT,
    READ_INSTRUCTION_MISSING_SEMICOLON
} ReadInstructionStatus;


typedef enum ParseInstructionStatus {
    PARSE_INSTRUCTION_OK,
    PARSE_INSTRUCTION_NULL,
    PARSE_INSTRUCTION_SYNTAX_ERROR,
    PARSE_INSTRUCTION_INVALID_VARIABLE,
    PARSE_INSTRUCTION_INVALID_BASE,
    PARSE_INSTRUCTION_INVALID_OPERATOR
} ParseInstructionStatus;


typedef enum ParseNumberStatus {
    PARSE_NUMBER_OK,
    PARSE_NUMBER_NULL,
    PARSE_NUMBER_INVALID_VALUE,
    PARSE_NUMBER_OUT_OF_RANGE
} ParseNumberStatus;


typedef enum ExecuteStatus {
    EXECUTE_OK,
    EXECUTE_NULL,
    EXECUTE_UNINITIALIZED_VARIABLE,
    EXECUTE_INPUT_ERROR,
    EXECUTE_VALUE_OUT_OF_RANGE
} ExecuteStatus;


typedef enum InstructionType {
    INSTRUCTION_BINARY,
    INSTRUCTION_NOT,
    INSTRUCTION_READ,
    INSTRUCTION_WRITE
} InstructionType;


typedef enum BinaryOperation {
    OP_OR,
    OP_AND,
    OP_IMPL,
    OP_REVERSE_IMPL,
    OP_EQUIV,
    OP_XOR,
    OP_COIMPL,
    OP_NAND,
    OP_NOR
} BinaryOperation;


typedef struct BoolStorage {
    unsigned int values[VAR_COUNT];
    bool initialized[VAR_COUNT];
} BoolStorage;


typedef struct Instruction {
    InstructionType type;

    size_t dst;
    size_t left;
    size_t right;

    unsigned int base;

    BinaryOperation operation;
} Instruction;


ReadInstructionStatus read_instruction(
    FILE *file,
    char **instruction
);

ParseInstructionStatus parse_instruction(
    const char *line,
    Instruction *result
);

ParseNumberStatus parse_unsigned_base(
    const char *string_num,
    unsigned int base,
    unsigned int *result
);

ExecuteStatus execute_instruction(
    const Instruction *instruction,
    BoolStorage *storage
);


void trace_variables(
    FILE *trace,
    const BoolStorage *storage,
    const char *title
);

void print_parse_error(
    FILE *trace,
    ParseInstructionStatus status
);

void print_execute_error(
    FILE *trace,
    ExecuteStatus status
);

void print_read_error(
    FILE *trace,
    ReadInstructionStatus status
);


static ParseInstructionStatus parse_base_slice(
    const char *line,
    size_t begin,
    size_t end,
    unsigned int *base
);

static ParseInstructionStatus parse_binary_operation(
    const char *operation,
    size_t length,
    BinaryOperation *result
);

static void unsigned_to_base(
    unsigned int value,
    unsigned int base,
    char *result
);


int main(int argc, char *argv[]) {

    /*
        Без trace:
            ./program input.txt

        С trace:
            ./program input.txt /trace trace.txt
    */

    if (argc != 2 && argc != 4) {
        printf("REFUSED - Invalid count of arguments!\n");
        return 1;
    }

    if (argc == 4 && strcmp(argv[2], "/trace") != 0) {
        printf("REFUSED - Invalid trace flag!\n");
        return 1;
    }

    if (argc == 4 && strcmp(argv[1], argv[3]) == 0) {
        printf("REFUSED - Input and trace file must be different!\n");
        return 1;
    }


    FILE *input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("REFUSED - Error opening input file\n");
        return 1;
    }


    FILE *trace = stdout;
    bool trace_is_file = false;

    if (argc == 4) {

        trace = fopen(argv[3], "w");

        if (trace == NULL) {
            fclose(input_file);

            printf("REFUSED - Error opening trace file\n");
            return 1;
        }

        trace_is_file = true;
    }


    BoolStorage storage = {0};

    int final_status = 0;


    while (1) {

        char *instruction_line = NULL;

        ReadInstructionStatus read_status =
            read_instruction(input_file, &instruction_line);


        if (read_status == READ_INSTRUCTION_EOF) {
            break;
        }


        if (read_status != READ_INSTRUCTION_OK) {

            print_read_error(trace, read_status);

            free(instruction_line);

            final_status = 1;
            break;
        }


        fprintf(trace, TRACE_SEPARATOR);
        fprintf(
            trace,
            "Instruction: %s;\n",
            instruction_line
        );


        trace_variables(
            trace,
            &storage,
            "Variables before:"
        );


        Instruction instruction_creep = {0};

        ParseInstructionStatus parse_status =
            parse_instruction(
                instruction_line,
                &instruction_creep
            );


        if (parse_status != PARSE_INSTRUCTION_OK) {

            print_parse_error(
                trace,
                parse_status
            );

            trace_variables(
                trace,
                &storage,
                "Variables after:"
            );

            free(instruction_line);
            continue;
        }


        ExecuteStatus execute_status =
            execute_instruction(
                &instruction_creep,
                &storage
            );


        if (execute_status != EXECUTE_OK) {

            print_execute_error(
                trace,
                execute_status
            );

        } else {

            fprintf(
                trace,
                "Status: OK\n"
            );
        }


        trace_variables(
            trace,
            &storage,
            "Variables after:"
        );


        free(instruction_line);
    }


    fclose(input_file);


    if (trace_is_file) {
        fclose(trace);
    }


    return final_status;
}


/*
    Читает файл ПОСИМВОЛЬНО.

    Сразу:
    - выкидывает whitespace;
    - выкидывает комментарии;
    - переводит буквы в lowercase;
    - собирает инструкцию до ';'.

    Таким образом:

        A :=
            B
            &
            C
        ;

    превращается в:

        a:=b&c
*/

ReadInstructionStatus read_instruction(
    FILE *file,
    char **instruction
) {

    if (file == NULL || instruction == NULL) {
        return READ_INSTRUCTION_NULL;
    }


    *instruction = NULL;


    size_t capacity = START_CAPACITY;
    size_t size = 0;


    char *buffer =
        malloc(capacity * sizeof(*buffer));

    if (buffer == NULL) {
        return READ_INSTRUCTION_MEMORY_ERROR;
    }


    int block_depth = 0;
    bool line_comment = false;


    while (1) {

        int c = fgetc(file);


        if (c == EOF) {

            if (ferror(file) != 0) {

                free(buffer);

                return READ_INSTRUCTION_FILE_ERROR;
            }


            if (block_depth > 0) {

                free(buffer);

                return READ_INSTRUCTION_UNCLOSED_COMMENT;
            }


            if (size == 0) {

                free(buffer);

                return READ_INSTRUCTION_EOF;
            }


            /*
                Что-то прочитали,
                но ';' так и не встретили.
            */

            free(buffer);

            return READ_INSTRUCTION_MISSING_SEMICOLON;
        }


        /*
            Сейчас внутри {...}
        */

        if (block_depth > 0) {

            if (c == '{') {
                block_depth++;

            } else if (c == '}') {
                block_depth--;
            }

            continue;
        }


        /*
            Сейчас внутри комментария %
        */

        if (line_comment) {

            if (c == '\n') {
                line_comment = false;
            }

            continue;
        }


        /*
            Начало однострочного комментария
        */

        if (c == '%') {

            line_comment = true;

            continue;
        }


        /*
            Начало многострочного комментария
        */

        if (c == '{') {

            block_depth = 1;

            continue;
        }


        /*
            Закрывающая } без открывающей {
        */

        if (c == '}') {

            free(buffer);

            return READ_INSTRUCTION_INVALID_COMMENT;
        }


        /*
            Инструкция закончилась
        */

        if (c == ';') {

            buffer[size] = '\0';

            *instruction = buffer;

            return READ_INSTRUCTION_OK;
        }


        /*
            Пробелы вообще не нужны
        */

        if (isspace((unsigned char)c)) {
            continue;
        }


        /*
            Места больше нет.
            Классика.
        */

        if (size + 1 >= capacity) {

            size_t new_capacity =
                capacity * 2;


            if (new_capacity <= capacity) {

                free(buffer);

                return READ_INSTRUCTION_MEMORY_ERROR;
            }


            char *temp =
                realloc(
                    buffer,
                    new_capacity * sizeof(*buffer)
                );


            if (temp == NULL) {

                free(buffer);

                return READ_INSTRUCTION_MEMORY_ERROR;
            }


            buffer = temp;
            capacity = new_capacity;
        }


        /*
            По условию регистр не важен.
        */

        buffer[size] =
            (char)tolower((unsigned char)c);

        size++;
    }
}


ParseInstructionStatus parse_instruction(
    const char *line,
    Instruction *result
) {

    if (line == NULL || result == NULL) {
        return PARSE_INSTRUCTION_NULL;
    }


    size_t length = strlen(line);


    if (length == 0) {
        return PARSE_INSTRUCTION_SYNTAX_ERROR;
    }


    /*
        ====================================
                    read / write
        ====================================
    */

    if (
        strncmp(line, "read(", 5) == 0 ||
        strncmp(line, "write(", 6) == 0
    ) {

        bool is_read =
            strncmp(line, "read(", 5) == 0;


        size_t command_length =
            is_read ? 5u : 6u;


        /*
            read(a,2)
            write(a,2)
        */

        if (
            length <= command_length + 3 ||
            line[length - 1] != ')'
        ) {
            return PARSE_INSTRUCTION_SYNTAX_ERROR;
        }


        if (!IS_VAR(line[command_length])) {
            return PARSE_INSTRUCTION_INVALID_VARIABLE;
        }


        if (line[command_length + 1] != ',') {
            return PARSE_INSTRUCTION_SYNTAX_ERROR;
        }


        unsigned int base = 0;


        ParseInstructionStatus base_status =
            parse_base_slice(
                line,
                command_length + 2,
                length - 1,
                &base
            );


        if (base_status != PARSE_INSTRUCTION_OK) {
            return base_status;
        }


        result->type =
            is_read
            ? INSTRUCTION_READ
            : INSTRUCTION_WRITE;


        result->dst =
            VAR_INDEX(
                line[command_length]
            );


        result->base = base;


        return PARSE_INSTRUCTION_OK;
    }


    /*
        ====================================
                    присваивания
        ====================================
    */


    if (length < 5) {
        return PARSE_INSTRUCTION_SYNTAX_ERROR;
    }


    if (!IS_VAR(line[0])) {
        return PARSE_INSTRUCTION_INVALID_VARIABLE;
    }


    if (
        line[1] != ':' ||
        line[2] != '='
    ) {
        return PARSE_INSTRUCTION_SYNTAX_ERROR;
    }


    result->dst =
        VAR_INDEX(line[0]);


    /*
        X := \W
    */

    if (line[3] == '\\') {

        if (
            length != 5 ||
            !IS_VAR(line[4])
        ) {
            return PARSE_INSTRUCTION_SYNTAX_ERROR;
        }


        result->type =
            INSTRUCTION_NOT;


        result->left =
            VAR_INDEX(line[4]);


        return PARSE_INSTRUCTION_OK;
    }


    /*
        Bинарная операция.

        Например:

            a:=b&c
            a:=b->c
            a:=b<>c
    */

    if (length < 6) {
        return PARSE_INSTRUCTION_SYNTAX_ERROR;
    }


    if (
        !IS_VAR(line[3]) ||
        !IS_VAR(line[length - 1])
    ) {
        return PARSE_INSTRUCTION_INVALID_VARIABLE;
    }


    size_t operation_length =
        length - 5;


    BinaryOperation operation;


    ParseInstructionStatus operation_status =
        parse_binary_operation(
            line + 4,
            operation_length,
            &operation
        );


    if (
        operation_status !=
        PARSE_INSTRUCTION_OK
    ) {
        return operation_status;
    }


    result->type =
        INSTRUCTION_BINARY;


    result->left =
        VAR_INDEX(line[3]);


    result->right =
        VAR_INDEX(line[length - 1]);


    result->operation =
        operation;


    return PARSE_INSTRUCTION_OK;
}


static ParseInstructionStatus parse_base_slice(
    const char *line,
    size_t begin,
    size_t end,
    unsigned int *base
) {

    if (
        line == NULL ||
        base == NULL ||
        begin >= end
    ) {
        return PARSE_INSTRUCTION_INVALID_BASE;
    }


    unsigned int value = 0;


    for (size_t i = begin; i < end; i++) {

        if (
            line[i] < '0' ||
            line[i] > '9'
        ) {
            return PARSE_INSTRUCTION_INVALID_BASE;
        }


        unsigned int digit =
            (unsigned int)(line[i] - '0');


        /*
            Проверка переполнения:

            value * 10 + digit
        */

        if (
            value >
            (UINT_MAX - digit) / 10u
        ) {
            return PARSE_INSTRUCTION_INVALID_BASE;
        }


        value =
            value * 10u + digit;
    }


    if (
        value < MIN_BASE ||
        value > MAX_BASE
    ) {
        return PARSE_INSTRUCTION_INVALID_BASE;
    }


    *base = value;


    return PARSE_INSTRUCTION_OK;
}


static ParseInstructionStatus parse_binary_operation(
    const char *operation,
    size_t length,
    BinaryOperation *result
) {

    if (
        operation == NULL ||
        result == NULL
    ) {
        return PARSE_INSTRUCTION_NULL;
    }


    /*
        Односимвольные операции
    */

    if (length == 1) {

        switch (operation[0]) {

            case '+':
                *result = OP_OR;
                return PARSE_INSTRUCTION_OK;

            case '&':
                *result = OP_AND;
                return PARSE_INSTRUCTION_OK;

            case '~':
                *result = OP_EQUIV;
                return PARSE_INSTRUCTION_OK;

            case '?':
                *result = OP_NAND;
                return PARSE_INSTRUCTION_OK;

            case '!':
                *result = OP_NOR;
                return PARSE_INSTRUCTION_OK;

            default:
                return PARSE_INSTRUCTION_INVALID_OPERATOR;
        }
    }


    /*
        Двухсимвольные операции
    */

    if (length == 2) {

        if (
            operation[0] == '-' &&
            operation[1] == '>'
        ) {

            *result = OP_IMPL;

            return PARSE_INSTRUCTION_OK;
        }


        if (
            operation[0] == '<' &&
            operation[1] == '-'
        ) {

            *result = OP_REVERSE_IMPL;

            return PARSE_INSTRUCTION_OK;
        }


        if (
            operation[0] == '<' &&
            operation[1] == '>'
        ) {

            *result = OP_XOR;

            return PARSE_INSTRUCTION_OK;
        }


        if (
            operation[0] == '+' &&
            operation[1] == '>'
        ) {

            *result = OP_COIMPL;

            return PARSE_INSTRUCTION_OK;
        }
    }


    return PARSE_INSTRUCTION_INVALID_OPERATOR;
}


/*
    Строка в системе base -> unsigned int.
*/

ParseNumberStatus parse_unsigned_base(
    const char *string_num,
    unsigned int base,
    unsigned int *result
) {

    if (
        string_num == NULL ||
        result == NULL
    ) {
        return PARSE_NUMBER_NULL;
    }


    if (
        base < MIN_BASE ||
        base > MAX_BASE ||
        string_num[0] == '\0'
    ) {
        return PARSE_NUMBER_INVALID_VALUE;
    }


    unsigned int value = 0;


    for (
        size_t i = 0;
        string_num[i] != '\0';
        i++
    ) {

        unsigned char c =
            (unsigned char)string_num[i];


        unsigned int digit;


        if (
            c >= '0' &&
            c <= '9'
        ) {

            digit =
                (unsigned int)(c - '0');

        } else if (
            c >= 'A' &&
            c <= 'Z'
        ) {

            digit =
                (unsigned int)(c - 'A')
                + 10u;

        } else if (
            c >= 'a' &&
            c <= 'z'
        ) {

            digit =
                (unsigned int)(c - 'a')
                + 10u;

        } else {

            return PARSE_NUMBER_INVALID_VALUE;
        }


        if (digit >= base) {
            return PARSE_NUMBER_INVALID_VALUE;
        }


        /*
            Защита от overflow:

            value * base + digit
        */

        if (
            value >
            (UINT_MAX - digit) / base
        ) {
            return PARSE_NUMBER_OUT_OF_RANGE;
        }


        value =
            value * base + digit;
    }


    *result = value;


    return PARSE_NUMBER_OK;
}


ExecuteStatus execute_instruction(
    const Instruction *instruction,
    BoolStorage *storage
) {

    if (
        instruction == NULL ||
        storage == NULL
    ) {
        return EXECUTE_NULL;
    }


    switch (instruction->type) {

        /*
            ===============================
                    BINARY
            ===============================
        */

        case INSTRUCTION_BINARY: {

            if (
                !storage->initialized[
                    instruction->left
                ] ||
                !storage->initialized[
                    instruction->right
                ]
            ) {
                return EXECUTE_UNINITIALIZED_VARIABLE;
            }


            unsigned int left =
                storage->values[
                    instruction->left
                ];


            unsigned int right =
                storage->values[
                    instruction->right
                ];


            unsigned int result = 0;


            switch (instruction->operation) {

                /*
                    OR
                */

                case OP_OR:

                    result =
                        left | right;

                    break;


                /*
                    AND
                */

                case OP_AND:

                    result =
                        left & right;

                    break;


                /*
                    A -> B
                    !A | B
                */

                case OP_IMPL:

                    result =
                        (~left) | right;

                    break;


                /*
                    A <- B
                    A | !B
                */

                case OP_REVERSE_IMPL:

                    result =
                        left | (~right);

                    break;


                /*
                    эквивалентность
                */

                case OP_EQUIV:

                    result =
                        ~(left ^ right);

                    break;


                /*
                    XOR
                */

                case OP_XOR:

                    result =
                        left ^ right;

                    break;


                /*
                    коимпликация

                    NOT(A -> B)

                    A & !B
                */

                case OP_COIMPL:

                    result =
                        left & (~right);

                    break;


                /*
                    NAND
                */

                case OP_NAND:

                    result =
                        ~(left & right);

                    break;


                /*
                    NOR
                */

                case OP_NOR:

                    result =
                        ~(left | right);

                    break;
            }


            storage->values[
                instruction->dst
            ] = result;


            storage->initialized[
                instruction->dst
            ] = true;


            return EXECUTE_OK;
        }


        /*
            ===============================
                        NOT
            ===============================
        */

        case INSTRUCTION_NOT:

            if (
                !storage->initialized[
                    instruction->left
                ]
            ) {
                return EXECUTE_UNINITIALIZED_VARIABLE;
            }


            storage->values[
                instruction->dst
            ] =
                ~storage->values[
                    instruction->left
                ];


            storage->initialized[
                instruction->dst
            ] = true;


            return EXECUTE_OK;


        /*
            ===============================
                        READ
            ===============================
        */

        case INSTRUCTION_READ: {

            char input_buffer[128];


            printf(
                "Input value for %c in base %u: ",
                (char)(
                    'A' + instruction->dst
                ),
                instruction->base
            );


            if (
                fgets(
                    input_buffer,
                    sizeof(input_buffer),
                    stdin
                ) == NULL
            ) {
                return EXECUTE_INPUT_ERROR;
            }


            size_t length =
                strlen(input_buffer);


            if (
                length > 0 &&
                input_buffer[length - 1] == '\n'
            ) {

                input_buffer[
                    length - 1
                ] = '\0';

            } else if (!feof(stdin)) {

                /*
                    Пользователь зачем-то
                    ввёл километровое число.
                */

                int c;

                while (
                    (c = getchar()) != '\n' &&
                    c != EOF
                ) {
                }

                return EXECUTE_INPUT_ERROR;
            }


            /*
                Разрешаем пробелы
                вокруг числа.
            */

            char *start =
                input_buffer;


            while (
                isspace(
                    (unsigned char)*start
                )
            ) {
                start++;
            }


            char *finish =
                start + strlen(start);


            while (
                finish > start &&
                isspace(
                    (unsigned char)finish[-1]
                )
            ) {
                finish--;
            }


            *finish = '\0';


            unsigned int value = 0;


            ParseNumberStatus parse_status =
                parse_unsigned_base(
                    start,
                    instruction->base,
                    &value
                );


            if (
                parse_status ==
                PARSE_NUMBER_OUT_OF_RANGE
            ) {
                return EXECUTE_VALUE_OUT_OF_RANGE;
            }


            if (
                parse_status !=
                PARSE_NUMBER_OK
            ) {
                return EXECUTE_INPUT_ERROR;
            }


            storage->values[
                instruction->dst
            ] = value;


            storage->initialized[
                instruction->dst
            ] = true;


            return EXECUTE_OK;
        }


        /*
            ===============================
                        WRITE
            ===============================
        */

        case INSTRUCTION_WRITE: {

            if (
                !storage->initialized[
                    instruction->dst
                ]
            ) {
                return EXECUTE_UNINITIALIZED_VARIABLE;
            }


            char output_buffer[
                CHAR_BIT *
                sizeof(unsigned int) +
                1
            ];


            unsigned_to_base(
                storage->values[
                    instruction->dst
                ],
                instruction->base,
                output_buffer
            );


            printf(
                "%s\n",
                output_buffer
            );


            return EXECUTE_OK;
        }
    }


    return EXECUTE_NULL;
}


/*
    unsigned int -> строка в base
*/

static void unsigned_to_base(
    unsigned int value,
    unsigned int base,
    char *result
) {

    static const char digits[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";


    char buffer[
        CHAR_BIT *
        sizeof(unsigned int) +
        1
    ];


    size_t count = 0;


    if (value == 0) {

        result[0] = '0';
        result[1] = '\0';

        return;
    }


    while (value != 0) {

        buffer[count] =
            digits[value % base];


        value /= base;

        count++;
    }


    for (
        size_t i = 0;
        i < count;
        i++
    ) {

        result[i] =
            buffer[
                count - i - 1
            ];
    }


    result[count] = '\0';
}


void trace_variables(
    FILE *trace,
    const BoolStorage *storage,
    const char *title
) {

    if (
        trace == NULL ||
        storage == NULL ||
        title == NULL
    ) {
        return;
    }


    fprintf(
        trace,
        "%s\n",
        title
    );


    bool any = false;


    for (
        size_t i = 0;
        i < VAR_COUNT;
        i++
    ) {

        if (storage->initialized[i]) {

            fprintf(
                trace,
                "  %c = %u (0x%X)\n",
                (char)('A' + i),
                storage->values[i],
                storage->values[i]
            );


            any = true;
        }
    }


    if (!any) {

        fprintf(
            trace,
            "  <no initialized variables>\n"
        );
    }
}


void print_parse_error(
    FILE *trace,
    ParseInstructionStatus status
) {

    if (trace == NULL) {
        return;
    }


    fprintf(
        trace,
        "Syntax/Semantic error: "
    );


    switch (status) {

        case PARSE_INSTRUCTION_NULL:

            fprintf(
                trace,
                "NULL pointer.\n"
            );

            break;


        case PARSE_INSTRUCTION_SYNTAX_ERROR:

            fprintf(
                trace,
                "invalid instruction syntax.\n"
            );

            break;


        case PARSE_INSTRUCTION_INVALID_VARIABLE:

            fprintf(
                trace,
                "invalid variable name.\n"
            );

            break;


        case PARSE_INSTRUCTION_INVALID_BASE:

            fprintf(
                trace,
                "base must be in range [2..36].\n"
            );

            break;


        case PARSE_INSTRUCTION_INVALID_OPERATOR:

            fprintf(
                trace,
                "invalid binary operator.\n"
            );

            break;


        case PARSE_INSTRUCTION_OK:

            break;
    }
}


void print_execute_error(
    FILE *trace,
    ExecuteStatus status
) {

    if (trace == NULL) {
        return;
    }


    fprintf(
        trace,
        "Runtime/Semantic error: "
    );


    switch (status) {

        case EXECUTE_NULL:

            fprintf(
                trace,
                "NULL pointer.\n"
            );

            break;


        case EXECUTE_UNINITIALIZED_VARIABLE:

            fprintf(
                trace,
                "attempt to use uninitialized variable.\n"
            );

            break;


        case EXECUTE_INPUT_ERROR:

            fprintf(
                trace,
                "invalid input value for read().\n"
            );

            break;


        case EXECUTE_VALUE_OUT_OF_RANGE:

            fprintf(
                trace,
                "input value does not fit unsigned int.\n"
            );

            break;


        case EXECUTE_OK:

            break;
    }
}


void print_read_error(
    FILE *trace,
    ReadInstructionStatus status
) {

    if (trace == NULL) {
        return;
    }


    fprintf(
        trace,
        "File/parser error: "
    );


    switch (status) {

        case READ_INSTRUCTION_NULL:

            fprintf(
                trace,
                "NULL pointer.\n"
            );

            break;


        case READ_INSTRUCTION_MEMORY_ERROR:

            fprintf(
                trace,
                "memory allocation error.\n"
            );

            break;


        case READ_INSTRUCTION_FILE_ERROR:

            fprintf(
                trace,
                "file reading error.\n"
            );

            break;


        case READ_INSTRUCTION_UNCLOSED_COMMENT:

            fprintf(
                trace,
                "unclosed block comment.\n"
            );

            break;


        case READ_INSTRUCTION_INVALID_COMMENT:

            fprintf(
                trace,
                "unexpected closing brace.\n"
            );

            break;


        case READ_INSTRUCTION_MISSING_SEMICOLON:

            fprintf(
                trace,
                "missing ';' at end of instruction.\n"
            );

            break;


        case READ_INSTRUCTION_OK:
        case READ_INSTRUCTION_EOF:

            break;
    }
}