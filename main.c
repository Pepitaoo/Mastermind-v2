#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "mastermind.h"
#include <time.h>

int main(int argc, char **argv)
{
    int try = 9;
    int index = 1;
    int index2 = 0;
    int *secret_code = NULL;

    srand(time(NULL));

    while (index < argc) {
            if (strcmp(argv[index], "-t") == 0 && index + 1 < argc) {
                try = atoi(argv[index+1]);
            }

            if (strcmp(argv[index], "-c") == 0 && index + 1 < argc) {
                secret_code = malloc(sizeof(int) * 4);
                index2 = 0;
                while (index2 <= 3) {
                    secret_code[index2] = argv[index+1][index2] - '0';
                    index2++;
                }
                if(valid_code(secret_code) == 0) {
                    printf("nahaann, try again\n");
                    return 0;
                }
            }
            index++;
    }
    
    if (secret_code == NULL) {
        secret_code = random_code();
    }

    show_function(secret_code, try);

    free(secret_code);
    return 0;
}




