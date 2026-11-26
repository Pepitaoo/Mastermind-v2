
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>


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




int* input_number(int* secret_code) {       //game.c
    int Well_placed = 0;
    int Misplaced = 0;
    int* array = malloc(sizeof(int) * 2);

    int* try_number = malloc(sizeof(int) * 4);
    int error = 0;
     
    int first_compare = 0;
    int seconde_compare = 0;
    int third_compare = 0;
    int fourth_compare = 0;
     
    char buffer[6];
    //take into account what the player writes
    int reade = read(0, buffer, 5);
    //Set up Ctrl+D to reset
    if (reade <= 0) 
    return NULL;
     
    // fill try_number
    while (third_compare <= 3) {
        if ((buffer[third_compare] < '0' || buffer[third_compare] > '8') && error == 0) {
            printf("Objection! this code isn’t a 4 digits code, between 0 and 8\n");
            error = 1;
            break;
        }
        try_number[third_compare] = buffer[third_compare] - '0';
        third_compare++;
    }
        
    // reset for reuse
    third_compare = 0;
        
    // check double
    while (third_compare <= 3) {
        fourth_compare = 0;
        while (fourth_compare <= 3) {
            if (third_compare != fourth_compare && try_number[third_compare] == try_number[fourth_compare] && error == 0) {
                printf("I am you-our are me, double not allowed\n");
                error = 1;
                break;
            }
            fourth_compare++;
        }
        third_compare++;
    }
        
    // check that the player's try is valid
    while (first_compare <= 3) {
        seconde_compare = 0;
        while (seconde_compare <= 3) {
            if (try_number[first_compare] == secret_code[seconde_compare]) {
                if (first_compare == seconde_compare){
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
        
    free(try_number);
        
    return array;
}





void show_function(int* secret_code, int try) {             //front.c
    //set up the game structure
    char* victory = "Oh no my treasure chest, you found the secret code !!";
    int round_account = 0;
    printf("find the secret code to open the treasure chest\n");
    printf("Please enter a valid guess\n");
        
    while (round_account < try) {
        int* array = input_number(secret_code);
        if (!array) {
            return;
        }
            
        int Well_placed = array[0];
        int Misplaced = array[1];
            
        printf("\n---\nRound %d\n", round_account);
        printf("Well placed pieces: %d\nMisplaced pieces: %d\n---\n", Well_placed, Misplaced);
                
        if (Well_placed == 4) {
            printf("%s\n", victory);
            printf("Congratz! You did it!\n");
            free(array);
            return;
        }
                
        free(array);
        round_account++;
    }
            
    printf("Lost! you were eaten by a shark\n");
}




int valid_code(int* your_code) {                        //game.c
    //Check that the settings selected by the player are valid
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

        
int main(int argc, char**argv) {            //main.c

    int try = 9;
    int index = 0;
    int index2 = 0;
    int* secret_code = NULL;
    
    while(index < argc) {
        //Set up the -c and -t checks and named the function.
        secret_code = NULL;
        index = 1;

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
                    printf("nahaann, try again");
                    return 0;
                }
            }
            index++;
        }

        if (secret_code == NULL) {
            secret_code = random_code();
        }

    }
    srand(time(NULL));
    show_function(secret_code, try);
    return 0;
}