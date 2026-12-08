//creer un code secret random
#include <stdlib.h>

int* random_code(int* code) {
    code = malloc(sizeof(int) * 4);
    if (code == NULL)
        return NULL;

    int index = 0;
    while (index < 4) {
        int digit = rand() % 9;      // chiffres 0 à 8
        int duplicate = 0;
        int index2 = 0;

        while (index2 < index) {
            if (code[index2] == digit) {
                duplicate = 1;
                break;
            }
            index2++;
        }

        if (duplicate == 0) {
            code[index] = digit;
            index++;                      // on n'avance que si le chiffre est valide
        }
    }
    return code;
}
//