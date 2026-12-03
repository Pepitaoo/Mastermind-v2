#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int valid_code(int *your_code)
{
    int index = 0;
    int index2 = 0;

    // check number 0-8
    while (index <= 3) {
        if (your_code[index] < 0 || your_code[index] > 8) {
            return 0;
        }
        index++;
    }

    // check double
    index = 0;
    while (index <= 3) {
        index2 = 0;
        while (index2 <= 3) {
            if (index != index2 && your_code[index] == your_code[index2]) {
                return 0;
            }
            index2++;
        }
        index++;
    }

    return 1;
}

int *compare_code(int *try_number, int *secret_code)
{
    int Well_placed = 0;
    int Misplaced = 0;
    int first_compare = 0;
    int seconde_compare = 0;
    int *array = malloc(sizeof(int) * 2);

    while (first_compare <= 3) {
        seconde_compare = 0;
        while (seconde_compare <= 3) {
            if (try_number[first_compare] == secret_code[seconde_compare]) {
                if (first_compare == seconde_compare) {
                    Well_placed++;
                }
                else {
                    Misplaced++;
                }
            }
            seconde_compare++;
        }
        first_compare++;
    }

    array[0] = Well_placed;
    array[1] = Misplaced;

    return array;
}


int* code_recover(int *secret_code, int* ctrl_d)
{
    int *try_number = malloc(sizeof(int) * 4);
    int third_compare = 0;
    *ctrl_d = 0;
    int fourth_compare = 0;
    int error = 0;
    char buffer[6];
    char c;
    int reade;
    int count = 0;

    while (1) {
        reade = read(0, &c, 1);

        // Ctrl+D
        if (reade == 0) {
            *ctrl_d = 1;
            free(try_number);
            return NULL;
        }
        // Erreur de lecture
        if (reade == -1) {
            free(try_number);
            return NULL;
        }
        // Fin de ligne
        if (c == '\n') {
            break;
        }
        // On garde les caractères jusqu'à la limite du buffer
        if (count < 5) {
            buffer[count] = c;
        }
        count++;
    }

    if (count != 4) {
        printf("Objection! You must enter exactly 4 digits\n");
        free(try_number);
        return NULL;
    }

    // fill try_number
    while (third_compare <= 3) {
        if ((buffer[third_compare] < '0' ||
            buffer[third_compare] > '8') && error == 0) {
            printf("Objection! this code isn’t between 0 and 8\n");
            error = 1;
            break;
        }
        try_number[third_compare] = buffer[third_compare] - '0';
        third_compare++;
    }

    if (error == 1) {
        free(try_number);
        return NULL;
    }

    // check double
    third_compare = 0;
    while (third_compare <= 3) {
        fourth_compare = 0;
        while (fourth_compare <= 3) {
            if (third_compare != fourth_compare &&
                try_number[third_compare] == try_number[fourth_compare] && error == 0) {
                printf("I am you-our are me, double not allowed\n");
                error = 1;
                break;
            }
            fourth_compare++;
        }
        third_compare++;
    }

    if (error == 1) {
        free(try_number);
        return NULL;
    }

    int *result = compare_code(try_number, secret_code);

    free(try_number);

    return result;
}

