#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <string.h>
#include <math.h> 

typedef enum CheckFlagStatus {
    CHECK_FLAG_STATUS_NULL,
    CHECK_FLAG_STATUS_INVALID_VALUE,
    CHECK_FLAG_STATUS_OK
} CheckFlagStatus;

typedef enum ParseIntStatus {
    PARSE_INT_STATUS_NULL,
    PARSE_INT_STATUS_INVALID_VALUE,
    PARSE_INT_STATUS_OK
} ParseIntStatus;

typedef enum FuctorialFuncStatus {
    FUCTORIAL_FUNC_STATUS_OK,
    FUCTORIAL_FUNC_STATUS_NULL,
    FUCTORIAL_FUNC_STATUS_OUT_OF_RANGE,
    FUCTORIAL_FUNC_STATUS_ERROR 
} FuctorialFuncStatus;

ParseIntStatus parse_int(const char *string_num, int *int_num);
CheckFlagStatus check_flag(const char *flag);
FuctorialFuncStatus fuctorial_func(const int n, long long *result);

int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("Invalid count of arguments!\n");
        return 1;
    }

    int num;
    ParseIntStatus parse_num_status = parse_int(argv[1], &num);

    switch(parse_num_status) {
        case PARSE_INT_STATUS_OK:
            break;

        case PARSE_INT_STATUS_NULL:
        case PARSE_INT_STATUS_INVALID_VALUE:
            printf("Invalid value of num. Num must be int bro\n");
            return 1;
    }


    CheckFlagStatus check_flag_status = check_flag(argv[2]);
    
    switch (check_flag_status) {
        case CHECK_FLAG_STATUS_NULL:
        case CHECK_FLAG_STATUS_INVALID_VALUE:
            printf("Invalid value of flag\n");
            return 1;
        case CHECK_FLAG_STATUS_OK:
            break;
    }

    switch (argv[2][1]) {
        case 'h':

            int abs_num = num;

            if (num < 0) {
                abs_num *= (-1);
            }
            int flag1 = 0;

            for (int i = 2; i < 101; i ++) {
                if (num % i == 0) {
                    printf("%d ", i);
                    flag1 ++;
                }
            }
            if (flag1 == 0) {
                printf("No such nums!\n");
            }
            return 0;
        case 'p':
            if (num <= 0) {
                printf("X is not a composite number or a prime number.\n");
                return 0;
            }
            for (int i = 2; i <= (num / i); i ++) {
                if (num % i == 0) {
                    printf("X is a composite number.\n");
                    return 0;
                }
            }
            printf("X is a prime number.\n");
            return 0;
        
        //стыбжено из П3.1
        case 's':
            if (num == 0) {
                printf("0\n");
                return 0;
            }

            unsigned int guslik_mask = ~(~0u << 4);
            char result[34];
            int count = 0;

            unsigned int num_buffer;

            if (num > 0) {
                num_buffer = (unsigned int)num;
            } else {
                num_buffer = (unsigned int)num;
                num_buffer = ~num_buffer;

                unsigned int carry = 1u;

                while (carry != 0u) {
                    unsigned int new_carry = num_buffer & carry;
                    num_buffer ^= carry;
                    carry = new_carry << 1;
                }
            }


            const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUV";

            while (num_buffer != 0) {
                        result[count] = (digits[(guslik_mask & num_buffer)]);
                        num_buffer >>= 4; 
                        count++;
            }

            if (num < 0) {
                printf("- ");
                for (int i = 1; i <= count ; i ++) {
                    printf("%c ", result[count - i]);
                }
            } else{
                for (int i = 0; i < count; i ++) {
                    printf("%c ", result[count - i - 1]);;
                }
            }
            return 0;
        case 'e':
            if (num < 1 || num > 10) {
                printf("Invalid value of num for flag -e\n");
                return 1;
            }
            for (int i = 1; i < 11; i ++) {
                for (int j = 1; j <= num; j ++) {
                    printf("%.0lf ", pow(i, j));
                }
                printf("\n");
                return 0;
            }

        case 'a': {
            long num1 = (long)abs(num);
            long sum = (num1 * ( num1 + 1)) / 2;
            if (num < 0) {
                sum *= -1;
            }
            printf("%ld", sum);
            return 0;
        }
        case 'f': {
            long long result;
            FuctorialFuncStatus status_result =  fuctorial_func(num, &result);
            switch(status_result) {
                case FUCTORIAL_FUNC_STATUS_NULL:
                case FUCTORIAL_FUNC_STATUS_OUT_OF_RANGE:
                case FUCTORIAL_FUNC_STATUS_ERROR:
                    printf("Invalid value of X\n");
                    return 0;
                case FUCTORIAL_FUNC_STATUS_OK:
                    printf("%lld\n", result);
            }
            return 0;
        }
    }
}

ParseIntStatus parse_int(const char *string_num, int *int_num) {

    if (string_num == NULL || int_num == NULL) {
        return PARSE_INT_STATUS_NULL;
    }

    if (strlen(string_num) > 10) {
        return PARSE_INT_STATUS_INVALID_VALUE;
    }

    char *end;
    long long_num = strtol(string_num, &end, 10);

    if (end == string_num || *end != '\0') {
        return PARSE_INT_STATUS_INVALID_VALUE;
    }

    if (long_num > INT_MAX || long_num < INT_MIN) {
        return PARSE_INT_STATUS_INVALID_VALUE;
    }

    *int_num = (int)long_num;
    return PARSE_INT_STATUS_OK;

}

CheckFlagStatus check_flag(const char *flag) {
    if (flag == NULL) {
        return CHECK_FLAG_STATUS_NULL;
    }

    if (strlen(flag) != 2) {
        return CHECK_FLAG_STATUS_INVALID_VALUE;
    }

    if (flag[0] != '-' && flag[0] != '/') {
        return CHECK_FLAG_STATUS_INVALID_VALUE;
    }

    if (flag[1] != 'h' && 
        flag[1] != 'p' && 
        flag[1] != 's' && 
        flag[1] != 'e' && 
        flag[1] != 'a' && 
        flag[1] != 'f') {
            return CHECK_FLAG_STATUS_INVALID_VALUE;
        }

    return CHECK_FLAG_STATUS_OK;
  
}

FuctorialFuncStatus fuctorial_func(const int n, long long *result) {
    if (result == NULL) {
        return FUCTORIAL_FUNC_STATUS_NULL;
    }

    if (n > 20 || n < 0) {
        return FUCTORIAL_FUNC_STATUS_OUT_OF_RANGE;
    }

    if (n == 0) {
        *result = 1;
         return FUCTORIAL_FUNC_STATUS_OK;
    }
    if (n == 1) {
        *result = 1;
         return FUCTORIAL_FUNC_STATUS_OK;
    }

    if (n > 1) {
        long long result1;
        FuctorialFuncStatus status = fuctorial_func(n - 1, &result1);
        if (status != FUCTORIAL_FUNC_STATUS_OK) return FUCTORIAL_FUNC_STATUS_ERROR;
        *result = result1 * n;
        return FUCTORIAL_FUNC_STATUS_OK;
    }

}