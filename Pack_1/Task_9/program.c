#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 11

typedef enum ParseIntStatus{
    PARSE_INT_OK,
    PARSE_INT_NULL,
    PARSE_INT_INVALID_VALUE,
    PARSE_INT_OUT_OF_RANGE
} ParseIntStatus;

ParseIntStatus parse_int(const char *num, int *result);
void task1_func(int *arr, const int size);
int comparator(const void *x, const void *y);

int main (int argc, char *argv[]) {

    if (argc != 3) {
        printf("Error1\n");
        return 1;
    }

    int a, b;

    ParseIntStatus a_status = parse_int(argv[1], &a);
    ParseIntStatus b_status = parse_int(argv[2], &b);

    if (a_status != PARSE_INT_OK || b_status != PARSE_INT_OK) {
        printf("Error2\n");
        return 1;
    }

    if (b < a) {
        printf("Invalid!3\n");
        return 1;
    }

    printf("\nTask1\n");

    int arr[SIZE];

    for (int i = 0; i < SIZE; i ++) {
        arr[i] = a + rand() % (b + 1 - a);
        printf("%d ", arr[i]);    
    }

    printf("\n");

    task1_func(arr, SIZE);

    for (int i = 0; i < SIZE; i ++) {
        printf("%d ", arr[i]);
    }

    /////////////////////////////////////////////////

    printf("\nTask2\n");
    int size_a = 10 + rand() % (1001 - 10);
    int size_b = 10 + rand() % (1001 - 10);

    int *arr_a = malloc(sizeof(*arr_a) * size_a);
    int *arr_b = malloc(sizeof(*arr_b) * size_b);

    if (arr_a == NULL || arr_b == NULL) {
        free(arr_a);
        free(arr_b);
        printf("Error4\n");
        return 1;
    }

    printf("\nA\n");

    for (int i = 0; i < size_a; i ++) {
        arr_a[i] = -1000 + rand() % (1000 + 1 + 1000);
        printf("%d ", arr_a[i]);    
    }

    printf("\n\n\nB\n");


    for (int i = 0; i < size_b; i ++) {
        arr_b[i] = -1000 + rand() % (1000 + 1 + 1000);
        printf("%d ", arr_b[i]);    
    }


    int *arr_c = malloc(sizeof(*arr_c) * size_a);
        if (arr_c == NULL) {
            free(arr_a);
            free(arr_b);
            printf("Error5\n");
            return 1;
        }

    printf("\n\n\nC\n");

    qsort(arr_b, size_b, sizeof(*arr_b), comparator);

    for (int i = 0; i < size_a; i ++) {
        int j1 = size_b;
        for (int j = 0; j < size_b; j ++) {
            if (arr_a[i] <= arr_b[j]) {
                j1 = j;
                break;
            }
        }
        int pipka;

        if (j1 == 0) {
            pipka = arr_b[0];
        } else if (j1 == size_b) {
            pipka = arr_b[size_b - 1];
        } else {
            pipka = abs(arr_a[i] - arr_b[j1]) <=
                    abs(arr_a[i] - arr_b[j1 - 1])
                    ? arr_b[j1]
                    : arr_b[j1 - 1];
        }

        arr_c[i] = arr_a[i] + pipka;

        printf("%d + %d = %d\n", arr_a[i], pipka, arr_c[i]);

    }


    free(arr_a);
    free(arr_b);
    free(arr_c);


    return 0;
}


ParseIntStatus parse_int(const char *num, int *result) {
    if (num == NULL || result == NULL) {
        return PARSE_INT_NULL;
    }

    if (strlen(num) > 10) {
        return PARSE_INT_INVALID_VALUE;
    }
    char *end;
    long long_result = strtol(num, &end, 10);
    if (end == num || *end != '\0') {
        return PARSE_INT_INVALID_VALUE;
    }

    if (long_result > INT_MAX || long_result < INT_MIN) {
        return PARSE_INT_OUT_OF_RANGE;
    }

    *result = (int)long_result;
    return PARSE_INT_OK;

}

void task1_func(int *arr, const int size) {

    int min_index = 0;
    int max_index = 0;


    for (int i = 1; i < size; i ++) {
        if (arr[min_index] > arr[i]) {
            min_index = i;
        }
        if (arr[max_index] < arr[i]) {
            max_index = i;
        }
    }

    int value = arr[max_index];

    arr[max_index] = arr[min_index];
    arr[min_index] = value;
}

int comparator(const void *x, const void *y) {
    
    const int *a = x;
    const int *b = y;

    if (*a > *b) {
        return 1;
    } else if (*a < *b) {
        return -1;
    }

    return 0;
    
}





