//creer un code secret random
#include <stdlib.h>

int* random_code() {            //extra.c
    //create a random secret code 
    int index_number = 0;
    int* array = malloc(sizeof(int) * 4);
    int* used = malloc(sizeof(int) * 4);
    int index = 0;

    while (index_number <= 3) {
         
        int wait = rand() % 9;

        while (index <= 3) {
        //I'm checking to make sure the code is valid
            if (index_number == 0 || index >= 0){
                array[index_number] = wait;
                used[index] = wait;
            }
            
            else if(array[index_number] == used[index]) {
                index-- ;
                break;
            }

            index++;
        }
        index = 0;
        index_number++;
    }
    return array;
}
