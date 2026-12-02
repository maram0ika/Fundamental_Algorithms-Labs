//эта лабораторная посвящается илюхе мэду
// сижу уже какой ночной час делаю это нечто 
// глаза слипаются а мозги окончательно отказываются работать
//а тут еще куча тупого однотипного кода который голова вообще отказывается восприниматься
// но илья при мне на насрале вместе со мной также страдает
//он уже часа 3 не может пройти крисанту
// и все равно сражается и не сдается!!!
//это реально мотивирует да

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>


typedef struct Student {
    unsigned int id;
    char *name; 
    char *surname;
    char *group;
    unsigned char *exam_grade; 
} Student;

typedef enum BinSearchStatus {
    BIN_SEARCH_OK,
    BIN_SEARCH_NON,
    BIN_SEARCH_NULL
} BinSearchStatus;

typedef enum ReadLineStatus{
    READ_LINE_OK,
    READ_LINE_EOF,
    READ_LINE_NULL,
    READ_LINE_MEMORY_ERROR,
    READ_LINE_FILE_ERROR
} ReadLineStatus;

typedef enum ParseStudentStatus {
    PARSE_STUDENT_OK,
    PARSE_STUDENT_NULL,
    PARSE_STUDENT_INVALID_VALUE,
    PARSE_STUDENT_MEMORY_ERROR
} ParseStudentStatus;

typedef enum ParseUnsignedIntStatus{
    PARSE_UNSIGNED_INT_OK,
    PARSE_UNSIGNED_INT_NULL,
    PARSE_UNSIGNED_INT_INVALID_VALUE,
    PARSE_UNSIGNED_INT_OUT_OF_RANGE
} ParseUnsignedIntStatus;

ReadLineStatus read_line(FILE *file, char **line);
ParseStudentStatus parse_student(char *line, Student *result);
ParseUnsignedIntStatus parse_unsigned_int(const char *num, unsigned int *result);


BinSearchStatus bin_search_group(const Student *students_arr, const char *group_item, size_t len_students_arr, int *result);
BinSearchStatus bin_search_name(const Student *students_arr, const char *name_item, size_t len_students_arr, int *result);
BinSearchStatus bin_search_surname(const Student *students_arr, const char *surname_item, size_t len_students_arr, int *result);
BinSearchStatus bin_search_id(const Student *students_arr, const int id_item, const size_t len_students_arr, int *result);

int surname_comparator(const void *x, const void *y);
int name_comparator(const void *x, const void *y);
int id_comparator(const void *x, const void *y);
int group_comparator(const void *x, const void *y);


void free_students(Student *students, size_t count);

int main(int argc, char *argv[]){
    if(argc != 3) {
        printf("REFUSED - Invalid counts of args!\n");
        return 1;
    }

    if (strcmp(argv[1], argv[2]) == 0) {
        printf("REFUSED — the input and output file names are the same. This shouldn t happen =(\n");
        return 1;       
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("REFUSED - Error opening the file with input data\n");
        return 1;
    }

    Student *students = NULL;
    size_t size_students = 0;

    ReadLineStatus file_line_status;

    do {
        char *file_line = NULL;
        file_line_status =  read_line(input_file, &file_line);

        switch (file_line_status) {
            case READ_LINE_OK:
                break;
            case READ_LINE_EOF:
                break;
            case READ_LINE_NULL:
            case READ_LINE_MEMORY_ERROR:
            case READ_LINE_FILE_ERROR:
                fclose(input_file);
                free(file_line);
                free_students(students, size_students);
                printf("REFUSED - Error reading the file - READ_LINE_FILE_ERROR\n");
                return 1;
        }

        if (file_line_status == READ_LINE_EOF) break;

        Student student_creep = {
             .id = 0,
             .name = NULL,
             .surname = NULL,
             .group = NULL,
             .exam_grade = calloc(5, sizeof(unsigned char))
        };

        if (student_creep.exam_grade == NULL) {
            printf("REFUSED - Memory error\n");
            fclose(input_file);
            free(file_line);
            free_students(students, size_students);
            return 1;
        }


        ParseStudentStatus student_status = parse_student(file_line, &student_creep);

        switch (student_status) {
            case PARSE_STUDENT_OK:
                break;
            case PARSE_STUDENT_NULL:
            case PARSE_STUDENT_INVALID_VALUE:
                fclose(input_file);
                free(file_line);
                free_students(students, size_students);
                printf("REFUSED - PARSE STUDENT ERROR");

                free(student_creep.name);
                free(student_creep.surname);
                free(student_creep.group);
                free(student_creep.exam_grade);

                return 1;
        }

        Student *temp = realloc(students, (size_students + 1) * sizeof(*students));
        if (temp == NULL) {
            fclose(input_file);
            free(file_line);
            free_students(students, size_students);
            printf("REFUSED - Memory error"); 
            
            free(student_creep.name);
            free(student_creep.surname);
            free(student_creep.group);
            free(student_creep.exam_grade);

            return 1;
        }

        students = temp;

        students[size_students] = student_creep;
        size_students ++;


        free(file_line);

    } while (file_line_status == READ_LINE_OK);

    fclose(input_file);

    //сейчас 4:22 смотрю мэда. он проходит бласфемуз и сосет

    //ура ура тупое интерактивное меню на милион строк ура ура ура
    int FLAG = 0;
    while (FLAG != 1488) {
        printf("Success!\n Surprisingly, you didn’t mess up the input data—well look at you, you mom's genius.\n");
        printf("Alright then! Go ahead—make the most of these 5 hours of my life.\n");

        printf("\n\n\nThe STUDENT DATABASE is ready for use\n");
        printf("number of students - %zu\n\n\n", size_students);

        printf("\n========== STUDENT DATABASE ==========\n\n");
        printf("1. Search students\n");
        printf("2. Sort students\n\n");
        printf("3. Export student information by ID\n");
        printf("4. Export students with above-average grades\n\n");
        printf("0. Exit\n\n");
        printf("Select an option: ");

        unsigned point;
        char *point_buffer = NULL;
        ReadLineStatus point_buffer_status = read_line(stdin, &point_buffer);
        if (point_buffer_status != READ_LINE_OK) {
            fclose(input_file);
            free(point_buffer);
            free_students(students, size_students);
            printf("REFUSED - AAAAAAAAA ERROR\n"); 
            return 1;
        }

        ParseUnsignedIntStatus point_status = parse_unsigned_int(point_buffer, &point);
        if (point_status != PARSE_UNSIGNED_INT_OK) {
            fclose(input_file);
            free(point_buffer);
            free_students(students, size_students);
            printf("REFUSED - AAAAAAAAA ERROR\n"); 
            return 1;
        }

        if (point > 5 || point < 0) {
            fclose(input_file);
            free(point_buffer);
            free_students(students, size_students);
            printf("REFUSED - AAAAAAAAA ERROR\n"); 
            return 1;
        }


        


        switch (point)
        {
        case 0:
            FLAG = 1488;
            break;

        case 1:
            printf("\n\n\n========== SEARCH STUDENTS ==========\n\n");
            printf("1. Search by ID\n");
            printf("2. Search by surname\n");
            printf("3. Search by name\n");
            printf("4. Search by group\n\n");
            printf("0. Back\n\n");
            printf("Select search criteria: ");

            unsigned int point1;
            char *point1_buffer = NULL;
            ReadLineStatus point1_buffer_status = read_line(stdin, &point1_buffer);
            if (point1_buffer_status != READ_LINE_OK) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            ParseUnsignedIntStatus point1_status = parse_unsigned_int(point1_buffer, &point1);
            if (point1_status != PARSE_UNSIGNED_INT_OK) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            if (point1 > 4 || point1 < 0) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }
            
            if (point1 == 0) {
                break;
            }

            printf("Enter a value:\n");
            char *value1_buffer = NULL;            
            ReadLineStatus value1_buffer_status = read_line(stdin, &point1_buffer);
            if (point1_buffer_status != READ_LINE_OK) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
                
            }

            int value1_result;

            if (point1 == 1) {

                int value1;
            
                ParseUnsignedIntStatus value1_status = parse_unsigned_int(value1_buffer, &value1);
                if (value1_status != PARSE_UNSIGNED_INT_OK) {
                    fclose(input_file);
                    free(value1_buffer);
                    free_students(students, size_students);
                    free(value1_buffer);
                    free(point1_buffer);
                    printf("REFUSED - AAAAAAAAA ERROR\n"); 
                    return 1;
                }

                qsort(students, size_students, sizeof(*students), id_comparator);
                BinSearchStatus bin_search_id_status = bin_search_id(students, value1, size_students, &value1_result);
                if (bin_search_id_status != BIN_SEARCH_OK) {
                    printf("NONONON\n");
                    free(value1_buffer);
                    free(point1_buffer);
                    break;
                }
                printf("%u %s %s %s", 
                    students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

                 printf("\ngardes - ");
                for (int j = 0; j < 5; j ++) {
                    printf("%u, ", students[value1_result].exam_grade[j]);
                }
                printf("\n");

                break;

            }

            if (point1 == 2) {

                qsort(students, size_students, sizeof(*students), id_comparator);
                BinSearchStatus bin_search_surname_status = bin_search_surname(students, value1_buffer, size_students, &value1_result);
                if (bin_search_surname_status != BIN_SEARCH_OK) {
                    printf("NONONON\n");
                    free(value1_buffer);
                    free(point1_buffer);
                    break;
                }
                printf("%u %s %s %s", 
                    students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

                printf("\ngardes - ");
                for (int j = 0; j < 5; j ++) {
                    printf("%u, ", students[value1_result].exam_grade[j]);
                }
                printf("\n");
                break;

            }

            if (point1 == 3) {

                qsort(students, size_students, sizeof(*students), id_comparator);
                BinSearchStatus bin_search_name_status = bin_search_name(students, value1_buffer, size_students, &value1_result);
                if (bin_search_name_status != BIN_SEARCH_OK) {
                    printf("NONONON\n");
                    free(value1_buffer);
                    free(point1_buffer);
                    break;
                }
                printf("%u %s %s %s", 
                    students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

                printf("\ngardes - ");
                for (int j = 0; j < 5; j ++) {
                    printf("%u, ", students[value1_result].exam_grade[j]);
                }
                printf("\n");
                break;

            }

            if (point1 == 4) {

                qsort(students, size_students, sizeof(*students), id_comparator);
                BinSearchStatus bin_search_group_status = bin_search_group(students, value1_buffer, size_students, &value1_result);
                if (bin_search_group_status != BIN_SEARCH_OK) {
                    printf("NONONON\n");
                    free(value1_buffer);
                    free(point1_buffer);
                    break;
                }
                printf("%u %s %s %s", 
                    students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

                printf("\ngardes - ");
                for (int j = 0; j < 5; j ++) {
                    printf("%u, ", students[value1_result].exam_grade[j]);
                }
                printf("\n");
                break;

            }

            break;


            case 2:
                printf("\n========== SORT STUDENTS ==========\n\n");
                printf("1. Sort by ID\n");
                printf("2. Sort by surname\n");
                printf("3. Sort by name\n");
                printf("4. Sort by group\n\n");
                printf("0. Back\n\n");
                printf("Select sorting criteria: ");

                unsigned int point2;
                char *point2_buffer = NULL;
                ReadLineStatus point2_buffer_status = read_line(stdin, &point2_buffer);
                if (point2_buffer_status != READ_LINE_OK) {
                    free(point2_buffer);
                    free_students(students, size_students);
                    printf("REFUSED - AAAAAAAAA ERROR\n"); 
                }

                ParseUnsignedIntStatus point2_status = parse_unsigned_int(point2_buffer, &point2);
                if (point2_status != PARSE_UNSIGNED_INT_OK) {
                    free(point2_buffer);
                    free_students(students, size_students);
                    printf("REFUSED - AAAAAAAAA ERROR\n"); 
                }

                if (point2 > 4 || point2 < 0) {
                    free(point2_buffer);
                    free_students(students, size_students);
                    printf("REFUSED - AAAAAAAAA ERROR\n"); 
                }

                if (point2 == 0) {
                    break;
                }

                printf("Enter a value:\n");
                char *value2_buffer = NULL;            
                ReadLineStatus value2_buffer_status = read_line(stdin, &point2_buffer);
                if (point2_buffer_status != READ_LINE_OK) {
                    free(point2_buffer);
                    free_students(students, size_students);
                    printf("REFUSED - AAAAAAAAA ERROR\n"); 
                    return 1;
                }

                if (point1 == 1) {

                    int value2;
                
                    ParseUnsignedIntStatus value2_status = parse_unsigned_int(value1_buffer, &value2);
                    if (value2_status != PARSE_UNSIGNED_INT_OK) {
                        free(value2_buffer);
                        free_students(students, size_students);
                        free(value2_buffer);
                        free(point2_buffer);
                        printf("REFUSED - AAAAAAAAA ERROR\n"); 
                        return 1;
                    }

                    qsort(students, size_students, sizeof(*students), id_comparator);

                    for (size_t j = 0; j < size_students; j ++) {
                        printf("%u %s %s %s", 
                            students[j].id,  
                            students[j].name,
                            students[j].surname, 
                            students[j].group);

                        printf("gardes - ");
                        for (int k = 0; k < 5; k ++) {
                            printf("%u, ", students[j].exam_grade[k]);
                        }
                        printf("\n");
                    }
                    printf("\n");

                    break;

                }

                if (point1 == 2) {

                    qsort(students, size_students, sizeof(*students), surname_comparator);

                    for (size_t j = 0; j < size_students; j ++) {
                        printf("%u %s %s %s", 
                            students[j].id,  
                            students[j].name,
                            students[j].surname, 
                            students[j].group);

                        printf("gardes - ");
                        for (int k = 0; k < 5; k ++) {
                            printf("%u, ", students[k].exam_grade[k]);
                        }
                        printf("\n");
                    }
                    printf("\n");

                    break;

                }

                if (point1 == 3) {

                    qsort(students, size_students, sizeof(*students), name_comparator);

                    for (size_t j = 0; j < size_students; j ++) {
                        printf("%u %s %s %s", 
                            students[j].id,  
                            students[j].name,
                            students[j].surname, 
                            students[j].group);

                        printf("gardes - ");
                        for (int k = 0; k < 5; k ++) {
                            printf("%u, ", students[k].exam_grade[k]);
                        }
                        printf("\n");
                    }
                    printf("\n");

                    break;

                }
                if (point1 == 4) {

                    qsort(students, size_students, sizeof(*students), group_comparator);

                    for (size_t j = 0; j < size_students; j ++) {
                        printf("%u %s %s %s", 
                            students[j].id,  
                            students[j].name,
                            students[j].surname, 
                            students[j].group);

                        printf("gardes - ");
                        for (int k = 0; k < 5; k ++) {
                            printf("%u, ", students[k].exam_grade[k]);
                        }
                        printf("\n");
                    }
                    printf("\n");

                    break;

                }

        case 3:

            FILE *output_file = fopen(argv[2], "w"); //флаг также очищает всю предыдущую инфу. те запись каждый раз в пустой файл

            if (output_file == NULL) {
                printf("Error - output file\n");
                
            }

            unsigned int point3;
            char *point3_buffer = NULL;
            ReadLineStatus point3_buffer_status = read_line(stdin, &point3_buffer);
            if (point1_buffer_status != READ_LINE_OK) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            ParseUnsignedIntStatus point3_status = parse_unsigned_int(point3_buffer, &point3);
            if (point3_status != PARSE_UNSIGNED_INT_OK) {
                fclose(input_file);
                free(point3_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            unsigned int point3_result;

            qsort(students, size_students, sizeof(*students), id_comparator);
            BinSearchStatus bin_search_id_status = bin_search_id(students, point3, size_students, &point3_result);
            if (bin_search_id_status != BIN_SEARCH_OK) {
                fprintf(output_file, "NONONON\n");
                free(point3_buffer);
                break;
            }
            fprintf(output_file, "%u %s %s %s", 
                students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

            int sum = 0;
            for (int j = 0; j < 5; j ++) {
                sum += students[value1_result].exam_grade[j];
            }
            fprintf(output_file, "\ngardes - %.2f", sum / 5);
            break;

            }

                    case 3:

            FILE *output_file = fopen(argv[2], "w"); //флаг также очищает всю предыдущую инфу. те запись каждый раз в пустой файл

            if (output_file == NULL) {
                printf("Error - output file\n");
                
            }

            unsigned int point3;
            char *point3_buffer = NULL;
            ReadLineStatus point3_buffer_status = read_line(stdin, &point3_buffer);
            if (point1_buffer_status != READ_LINE_OK) {
                fclose(input_file);
                free(point1_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            ParseUnsignedIntStatus point3_status = parse_unsigned_int(point3_buffer, &point3);
            if (point3_status != PARSE_UNSIGNED_INT_OK) {
                fclose(input_file);
                free(point3_buffer);
                free_students(students, size_students);
                printf("REFUSED - AAAAAAAAA ERROR\n"); 
                return 1;
            }

            unsigned int point3_result;

            qsort(students, size_students, sizeof(*students), id_comparator);
            BinSearchStatus bin_search_id_status = bin_search_id(students, point3, size_students, &point3_result);
            if (bin_search_id_status != BIN_SEARCH_OK) {
                fprintf(output_file, "NONONON\n");
                free(point3_buffer);
                break;
            }
            fprintf(output_file, "%u %s %s %s", 
                students[value1_result].id,  
                    students[value1_result].name,
                    students[value1_result].surname, 
                    students[value1_result].group);

            int sum = 0;
            for (int j = 0; j < 5; j ++) {
                sum += students[value1_result].exam_grade[j];
            }
            fprintf(output_file, "\ngardes - %.2f", sum / 5);
            break;

            }


             

        }

    



    return 0;
}

ReadLineStatus read_line(FILE *file, char **line) {
    if (file == NULL || line == NULL) {
        return READ_LINE_NULL;
    }

    *line = NULL;

    char *buffer_line = NULL;
    size_t size_buffer_line = 0;
    int c = fgetc(file);

    if (c == EOF ) {
        if (feof(file) != 0 ) {
        return READ_LINE_EOF;
    } else if (ferror(file) != 0) {
        return READ_LINE_FILE_ERROR;
    }}

    while (c != '\n' && c != EOF) {
        char *temp = realloc(buffer_line, (size_buffer_line + 1) * sizeof(*buffer_line));
        if (temp == NULL) {
            free(buffer_line);
            return READ_LINE_MEMORY_ERROR;
        }
        buffer_line = temp;
        buffer_line[size_buffer_line] = c;
        size_buffer_line ++;
        
        c = fgetc(file);
    }

    char *temp = realloc(buffer_line, (size_buffer_line + 1) * sizeof(*buffer_line));
        if (temp == NULL) {
            free(buffer_line);
            return READ_LINE_MEMORY_ERROR;
        }
    buffer_line = temp;
    buffer_line[size_buffer_line] = '\0';

    if (c == EOF && ferror(file) != 0) {
        free(buffer_line);
        return READ_LINE_FILE_ERROR;
    }
    
    *line = buffer_line;
    return READ_LINE_OK;

}

void free_students(Student *students, size_t count) {
    if (students == NULL) {
        return;
    }

    for (size_t i = 0; i < count; i++) {
        free(students[i].name);
        free(students[i].surname);
        free(students[i].group);
        free(students[i].exam_grade);
    }

    free(students);
}


ParseStudentStatus parse_student(char *line, Student *result) {

    if (line == NULL || result == NULL) {
        return PARSE_STUDENT_NULL;
    }

    char *student_buffer[9];
    
    char *mini_student_buffer = strtok(line, " ");
    int count = 0;

    while (mini_student_buffer != NULL && count < 9) {
        student_buffer[count] = mini_student_buffer;
        count ++;
        mini_student_buffer = strtok(NULL, " ");
    }

    if (count != 9) {
        return PARSE_STUDENT_INVALID_VALUE;
    }

    Student student1 = {0};
    student1.exam_grade = result->exam_grade;


    //id
    unsigned int student_id;
    ParseUnsignedIntStatus student_id_status = parse_unsigned_int(student_buffer[0], &student_id);
    if(student_id_status != PARSE_UNSIGNED_INT_OK) {
        return PARSE_STUDENT_INVALID_VALUE;
    }
    student1.id = (unsigned int)student_id;

    //name and surname

    size_t name_size = 0;
    size_t surname_size = 0;
    for (int p = 0; student_buffer[1][p] != '\0'; p ++) {
        name_size ++;
        if (!((student_buffer[1][p] >= 'A' && student_buffer[1][p] <= 'Z') || (student_buffer[1][p] >= 'a' && student_buffer[1][p] <= 'z'))) {
            return  PARSE_STUDENT_INVALID_VALUE;
    }
    if (name_size < 1)  {
         return PARSE_STUDENT_INVALID_VALUE;
    }

    student1.name = malloc(sizeof(*student1.name) * (name_size + 1));

    if (student1.name == NULL) {
        return PARSE_STUDENT_MEMORY_ERROR;
    }
    for (int i = 0; i < name_size; i ++) {
        student1.name[i] = student_buffer[1][i];
    }
    student1.name[name_size] = '\0';


    for (int p = 0; student_buffer[2][p] != '\0'; p ++) {
        surname_size ++;
        if (!((student_buffer[2][p] >= 'A' && student_buffer[2][p] <= 'Z') || (student_buffer[2][p] >= 'a' && student_buffer[2][p] <= 'z'))) {
            return PARSE_STUDENT_INVALID_VALUE;
        }
    }
    if (surname_size < 1)  {
        return PARSE_STUDENT_INVALID_VALUE;
    }

    student1.surname = malloc(sizeof(*student1.surname) * (surname_size + 1));

    if (student1.surname == NULL) {
        return PARSE_STUDENT_MEMORY_ERROR;
    }

    for (int i = 0; i < surname_size; i ++) {
        student1.surname[i] = student_buffer[2][i];
    }
    student1.surname[surname_size] = '\0';


    //group - > M8O-***БВ-25
    if (strlen(student_buffer[3]) == 0) {
        return PARSE_STUDENT_INVALID_VALUE;
    }
    student1.group = malloc((strlen(student_buffer[3]) + 1) * sizeof(*student1.group));
    if (student1.group == NULL) {
        return PARSE_STUDENT_INVALID_VALUE;
    }
    for (int i = 0; i < strlen(student_buffer[3]); i ++ ) {
        student1.group[i] = strlen(student_buffer[3][i]);
    }

    student1.group[strlen(student_buffer[3])] = '\0';


    //оценки

    for (int i = 0; i < 5; i ++) {
        unsigned int pipka;
        ParseUnsignedIntStatus pipka_status = parse_unsigned_int(student_buffer[4 + i], &pipka);
        
        if (pipka_status != PARSE_UNSIGNED_INT_OK) {
            return PARSE_STUDENT_INVALID_VALUE;
        }
        if (pipka > 5 || pipka < 2) {
            return PARSE_STUDENT_INVALID_VALUE;
        }
        student1.exam_grade[i] = (unsigned int)pipka;
    }

    *result = student1;

    return PARSE_STUDENT_OK;
    }
}


ParseUnsignedIntStatus parse_unsigned_int(const char *num, unsigned int *result) {
    if (num == NULL || result == NULL) {
        return PARSE_UNSIGNED_INT_NULL;
    }
    char *end;
    long long_result = strtol(num, &end, 10);
    if (end == num || *end != '\0') {
        return PARSE_UNSIGNED_INT_INVALID_VALUE;
    }
    if (long_result > UINT_MAX || long_result < 0) {
        return PARSE_UNSIGNED_INT_OUT_OF_RANGE;
    }
    *result = (unsigned int)long_result;
    return PARSE_UNSIGNED_INT_OK;
}


int id_comparator(const void *x, const void *y) {
    
    const Student *a = x;
    const Student *b = y;

    if (a->id > b->id) {
        return 1;
    } else if (a->id < b->id) {
        return -1;
    }

    return 0;
    
}

int name_comparator(const void *x, const void *y) {
    
    const Student *a = x;
    const Student *b = y;

    int status =  strcmp(a->name, b->name);

    if (status > 0) {
        return 1;
    } else if (status < 0) {
        return -1;
    }

    return 0;
    
}

int surname_comparator(const void *x, const void *y) {
    
    const Student *a = x;
    const Student *b = y;

    int status =  strcmp(a->surname, b->surname);

    if (status > 0) {
        return 1;
    } else if (status < 0) {
        return -1;
    }

    return 0;
    
}

int groupname_comparator(const void *x, const void *y) {
    
    const Student *a = x;
    const Student *b = y;

    int status =  strcmp(a->group, b->group);

    if (status > 0) {
        return 1;
    } else if (status < 0) {
        return -1;
    }

    return 0;
    
}


BinSearchStatus bin_search_id(const Student *students_arr, const int id_item, const size_t len_students_arr, int *result) {
        //id item в майне проверии через парсировку так что пофиг
        if (students_arr == NULL || result == NULL) {
            return  BIN_SEARCH_NULL;
        }

        if (len_students_arr == 0) {
            return BIN_SEARCH_NON;
        }

        int low = 0;
        int high = len_students_arr - 1;

        while (low <= high) {
            int mid = (low + high) / 2;
            int guess = students_arr[mid].id;

            if (guess == id_item) {
                *result = mid;
                return  BIN_SEARCH_OK;
            }

            if (guess > id_item) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return BIN_SEARCH_NON;
}

BinSearchStatus bin_search_name(const Student *students_arr, const char *name_item, const size_t len_students_arr, int *result) {

        if (students_arr == NULL || result == NULL || name_item == NULL) {
            return  BIN_SEARCH_NULL;
        }

        if (len_students_arr == 0) {
            return BIN_SEARCH_NON;
        }

        int low = 0;
        int high = len_students_arr - 1;

        while (low <= high) {
            int mid = (low + high) / 2;
            Student guess = students_arr[mid];
            int cmp = strcmp(guess.name, name_item);

            if (cmp == 0) {
                *result = mid;
                return  BIN_SEARCH_OK;
            }

            if (cmp > 0) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return BIN_SEARCH_NON;
}

BinSearchStatus bin_search_surname(const Student *students_arr, const char *surname_item, const size_t len_students_arr, int *result) {

        if (students_arr == NULL || result == NULL || surname_item == NULL) {
            return  BIN_SEARCH_NULL;
        }

        if (len_students_arr == 0) {
            return BIN_SEARCH_NON;
        }

        int low = 0;
        int high = len_students_arr - 1;

        while (low <= high) {
            int mid = (low + high) / 2;
            Student guess = students_arr[mid];
            int cmp = strcmp(guess.surname, surname_item);

            if (cmp == 0) {
                *result = mid;
                return  BIN_SEARCH_OK;
            }

            if (cmp > 0) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return BIN_SEARCH_NON;
}

BinSearchStatus bin_search_group(const Student *students_arr, const char *group_item, const size_t len_students_arr, int *result) {

        if (students_arr == NULL || result == NULL || group_item == NULL) {
            return  BIN_SEARCH_NULL;
        }

        if (len_students_arr == 0) {
            return BIN_SEARCH_NON;
        }

        int low = 0;
        int high = len_students_arr - 1;

        while (low <= high) {
            int mid = (low + high) / 2;
            Student guess = students_arr[mid];
            int cmp = strcmp(guess.group, group_item);

            if (cmp == 0) {
                *result = mid;
                return  BIN_SEARCH_OK;
            }

            if (cmp > 0) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return BIN_SEARCH_NON;
}