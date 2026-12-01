
#ifndef GAME_H
#define GAME_H

int* random_code();

void show_function(int* secret_code, int max_try);

int* compare_code(int *try_number, int *secret_code);

int* code_recover(int* secret_code, int* crtl_d);

int valid_code(int* your_code);

int main(int argc, char**argv);

#endif
