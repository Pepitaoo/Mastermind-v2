#include <stdio.h>
#include "mastermind.h"
#include <stdlib.h>
/*
void show_function(int* secret_code, int try) {             //front.c
    //set up the game structure
    char* victory = "Oh no my treasure chest, you found the secret code !!";
    int round_account = 0;
    printf("find the secret code to open the treasure chest\n");
    printf("Please enter a valid guess\n");
        
    while (round_account < try) {
        int* array = code_recover(secret_code);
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
*/


#include <stdio.h>
#include "mastermind.h"
#include <stdlib.h>

void show_function(int *secret_code, int try)
{
    char *victory = "Oh no my treasure chest, you found the secret code !!\n";
    int round_account = 0;
    int ctrl_d = 0;

    printf("find the secret code to open the treasure chest\n");
    printf("Please enter a valid guess\n");

    while (round_account < try) {
        int *array = code_recover(secret_code, &ctrl_d);

        // Ctrl+D : quitter le jeu
        if (ctrl_d == 1) {
            return;
        }

        // Erreur de saisie : recommencer sans compter le tour
        if (!array) {
            continue;
        }

        int Well_placed = array[0];
        int Misplaced = array[1];

        round_account++;

        printf("\n---\nRound %d\n", round_account);
        printf("Well placed pieces: %d\nMisplaced pieces: %d\n---\n",
            Well_placed, Misplaced);

        if (Well_placed == 4) {
            printf("%s\n", victory);
            printf("Congratz! You did it!\n");
            free(array);
            return;
        }

        free(array);
    }

    printf("Lost! you were eaten by a shark\n");
}
