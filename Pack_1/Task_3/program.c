#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>
#include <math.h>
#include <float.h>
#include <stdarg.h>

typedef enum CheckFlagStatus {
    FLAG_NULL,
    FLAG_INVALID_VALUE,
    FLAG_OK_Q,
    FLAG_OK_M,
    FLAG_OK_T
} CheckFlagStatus;

typedef enum ParseNumStatus  {
    PARSE_NUM_NULL,
    PARSE_NUM_INVALID_VALUE,
    PARSE_NUM_OUT_OF_RANGE,
    PARSE_NUM_OKS
} ParseNumStatus;

typedef enum FlagQFuncStatus {
    FLAG_Q_NULL,
    FLAG_Q_ALL_COFFICIENTS_ZERO,
    FLAG_Q_NO_ROOT,
    FLAG_Q_ONE_ROOT,
    FLAG_Q_TWO_ROOT
} FlagQFuncStatus;

CheckFlagStatus check_flag(const char *flag);
ParseNumStatus parse_double(const char *str_num, double *double_num);
ParseNumStatus parse_int(const char *str_num, int *int_num);
FlagQFuncStatus flag_q_func(const double *coefficients, const double eps, double *x1, double *x2 );

int main(int argc, char **argv) {
    
    if (argc < 2) {
        printf("Invalid count of arguments!\n");
        return 1;
    }

    CheckFlagStatus flag_status = check_flag(argv[1]);

    switch(flag_status) {

        case FLAG_NULL:
        case FLAG_INVALID_VALUE:
            printf("Invalid value of flag!\n");
            return 1;


        case FLAG_OK_Q: {
            if (argc != 6) {
                printf("Invalid count of arguments!\n");
                return 1;
            }

            double eps_q;

            double num_q_1;
            double num_q_2;
            double num_q_3;

            ParseNumStatus status_eps_q = parse_double(argv[2], &eps_q);

            ParseNumStatus status_num_q_1 = parse_double(argv[3], &num_q_1);
            ParseNumStatus status_num_q_2 = parse_double(argv[4], &num_q_2);
            ParseNumStatus status_num_q_3 = parse_double(argv[5], &num_q_3);

            if (status_eps_q != PARSE_NUM_OKS ||
                status_num_q_1 != PARSE_NUM_OKS || 
                status_num_q_2 != PARSE_NUM_OKS || 
                status_num_q_3 != PARSE_NUM_OKS ) {

                    printf("Error - invalid values!\n");
                    return 1;
            }
                        
            if (eps_q <= 0.0) {
                printf("Invalid values!\n");
                return 1;
            }

            double permutations[6][3] = {
                {num_q_1, num_q_2, num_q_3},
                {num_q_1, num_q_3, num_q_2},
                {num_q_2, num_q_1, num_q_3},
                {num_q_2, num_q_3, num_q_1},
                {num_q_3, num_q_1, num_q_2},
                {num_q_3, num_q_2, num_q_1}
            };

            for (int i = 0; i < 6; i++) {

                int duplicate = 0;

                for (int j = 0; j < i; j++) {

                    if (
                        fabs(
                            permutations[i][0] -
                            permutations[j][0]
                        ) < eps_q &&

                        fabs(
                            permutations[i][1] -
                            permutations[j][1]
                        ) < eps_q &&

                        fabs(
                            permutations[i][2] -
                            permutations[j][2]
                        ) < eps_q
                    ) {
                        duplicate = 1;
                        break;
                    }
                }

                if (duplicate) {
                    continue;
                }

                double x1 = 0.0;
                double x2 = 0.0;

                FlagQFuncStatus status_q = flag_q_func(permutations[i], eps_q, &x1, &x2);

                printf("\nEquation: %lfx^2 + %lfx + %lf = 0 -> ", permutations[i][0], permutations[i][1], permutations[i][2]
                );

                switch(status_q) {

                    case FLAG_Q_NULL:
                        printf("Error!\n");
                        return 1;

                    case FLAG_Q_ALL_COFFICIENTS_ZERO:
                        printf("Infinite number of solutions\n");
                        break;

                    case FLAG_Q_NO_ROOT:
                        printf("No solutions\n");
                        break;

                    case FLAG_Q_ONE_ROOT:
                        printf("One root: x = %lf\n",x1);
                        break;

                    case FLAG_Q_TWO_ROOT:
                        printf( "Two roots: x1 = %lf, x2 = %lf\n", x1, x2);
                        break;
                }
            }

            return 0;
        }




        case FLAG_OK_M: {
            if (argc != 4) {
                printf("Invalid count of arguments!\n");
                return 1;
            }
            
            int num_m_1;
            int num_m_2;

            ParseNumStatus status_num_m_1 = parse_int(argv[2], &num_m_1);
            ParseNumStatus status_num_m_2 =  parse_int(argv[3], &num_m_2);

            if (status_num_m_1 != PARSE_NUM_OKS || status_num_m_2 != PARSE_NUM_OKS) {
                printf("Error - invalid values!\n");
                return 1;
            }

            if (num_m_1 == 0 || num_m_2 == 0) {
                printf("The numbers must be non-zero!\n!");
                return 1;
            }

            if (num_m_1 % num_m_2 == 0) {
                printf("Yes, the numbers are multiples\n");
                return 0;
            }

            printf("No, the number 1 is not a multiple of the number 2\n");
            return 0;

        }

        case FLAG_OK_T: {

            if (argc != 6) {
                printf("Invalid count of arguments!\n");
                return 1;
            }

            double eps_t;

            double num_t_1;
            double num_t_2;
            double num_t_3;

            ParseNumStatus status_eps_t = parse_double(argv[2], &eps_t);

            ParseNumStatus status_num_t_1 = parse_double(argv[3], &num_t_1);
            ParseNumStatus status_num_t_2 = parse_double(argv[4], &num_t_2);
            ParseNumStatus status_num_t_3 = parse_double(argv[5], &num_t_3);

            if (status_eps_t != PARSE_NUM_OKS ||
                status_num_t_1 != PARSE_NUM_OKS || 
                status_num_t_2 != PARSE_NUM_OKS || 
                status_num_t_3 != PARSE_NUM_OKS ) {

                    printf("Error - invalid values!\n");
                    return 1;
            }

            if (eps_t <= 0.0 ||
                num_t_1 <= 0.0 ||
                num_t_2 <= 0.0 ||
                num_t_3 <= 0.0) {
                printf("Invalid values!\n");
                return 1;
            }

           if (fabs(num_t_1 * num_t_1 +
                    num_t_2 * num_t_2 -
                    num_t_3 * num_t_3) < eps_t ||

                fabs(num_t_1 * num_t_1 +
                    num_t_3 * num_t_3 -
                    num_t_2 * num_t_2) < eps_t ||

                fabs(num_t_2 * num_t_2 +
                    num_t_3 * num_t_3 -
                    num_t_1 * num_t_1) < eps_t) {
                    printf("Yes, the parameters can form a right-angled triangle\n");
                    return 0;
            }

            printf("No, the parameters do not form a right-angled triangle\n");
            return 0;
        }

    }

}



CheckFlagStatus check_flag(const char *flag) {
    if (flag == NULL) {
        return FLAG_NULL;
    }

    if (strlen(flag) != 2) {
        return FLAG_INVALID_VALUE;
    }

    if (flag[0] != '-' && flag[0] != '/') {
        return FLAG_INVALID_VALUE;
    }

    if (flag[1] == 'q') {
        return FLAG_OK_Q;
    }
    if (flag[1] == 'm') {
        return FLAG_OK_M;
    }
    if (flag[1] == 't') {
        return FLAG_OK_T;
    }

    return FLAG_INVALID_VALUE;


}

ParseNumStatus parse_double(const char *str_num, double *double_num) {

    if (str_num == NULL || double_num == NULL) {
        return PARSE_NUM_NULL;
    }

    if (strlen(str_num) > 48) {
        return PARSE_NUM_INVALID_VALUE;
    }

    char *end;
    long double long_double_num = strtold(str_num, &end);

    if (end == str_num || *end != '\0') {
        return PARSE_NUM_INVALID_VALUE;
    }

    //бесконечность не предел!
    if (!isfinite(long_double_num)) {
        return PARSE_NUM_INVALID_VALUE;
    }

    // FLT_MIN  дает минимально нормадизованное число
    if (long_double_num > DBL_MAX || long_double_num < - DBL_MAX) {
        return PARSE_NUM_OUT_OF_RANGE;
    } 

    *double_num = long_double_num;
    return PARSE_NUM_OKS;


}

ParseNumStatus parse_int(const char *str_num, int *int_num) {

    if (str_num == NULL || int_num == NULL) {
        return PARSE_NUM_NULL;
    }

    if (strlen(str_num) > 11) {
        return PARSE_NUM_INVALID_VALUE;
    }

    char *end;
    long long_num = strtol(str_num, &end, 10);

    if (end == str_num || *end != '\0') {
        return PARSE_NUM_INVALID_VALUE;
    }

    if (long_num > INT_MAX || long_num < INT_MIN) {
        return PARSE_NUM_OUT_OF_RANGE;
    }

    *int_num = (int)long_num;
    return PARSE_NUM_OKS;
}

FlagQFuncStatus flag_q_func(const double *coefficients, const double eps, double *x1, double *x2 ){
    if (coefficients == NULL || x1 == NULL || x2 == NULL) {
        return FLAG_Q_NULL;
    }

    double a = coefficients[0];
    double b = coefficients[1];
    double c = coefficients[2];

    if (fabs(a) < eps && 
        fabs(b) < eps && 
        fabs(c) < eps) {
        return FLAG_Q_ALL_COFFICIENTS_ZERO;
    }

    if (fabs(a) < eps && 
        fabs(b) < eps) {
        return FLAG_Q_NO_ROOT;
    }


    if (fabs(a) < eps) {
        *x1 = -c / b;
        return FLAG_Q_ONE_ROOT;
    }


    double discriminant = b * b - 4.0 * a * c;


    if (fabs(discriminant) < eps) {
        *x1 = -b / (2.0 * a);
        return FLAG_Q_ONE_ROOT;
    }

    if (discriminant < 0.0) {
        return FLAG_Q_NO_ROOT;
    }

    double sqrt_discriminant = sqrt(discriminant);

    *x1 = (-b + sqrt_discriminant) / (2.0 * a);

    *x2 = (-b - sqrt_discriminant) / (2.0 * a);

    return FLAG_Q_TWO_ROOT;
}
    
