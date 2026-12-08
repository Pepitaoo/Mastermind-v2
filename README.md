# Mastermind
graouuuh
## Description

Mastermind is a code-breaking game developed in C.

The goal is to guess a secret code made of 4 different digits, ranging from 0 to 8.

The player must find the secret code within a limited number of attempts.

## Game Rules

- The secret code contains exactly 4 digits.
- Each digit must be between 0 and 8.
- Repeated digits are not allowed.
- The player has 9 attempts by default.
- After each guess, the program displays:
  - **Well placed pieces:** the number of correct digits in the correct position.
  - **Misplaced pieces:** the number of correct digits in the wrong position.
- Invalid inputs do not count as attempts.
- Pressing Ctrl+D exits the game.

## Features

- Random generation of a valid secret code.
- Ability to choose a custom secret code.
- Ability to change the number of attempts.
- Input validation.
- Duplicate digit detection.
- Comparison between the player's guess and the secret code.

## Compilation

Compile the project using:

```bash
gcc -Wall -Wextra -Werror *.c -o mastermind
```

## Usage

Start the game with the default settings:

```bash
./mastermind
```

### Available Options

**-c:** Set a custom secret code.

Example:

```bash
./mastermind -c 1234
```

**-t:** Set the number of attempts.

Example:

```bash
./mastermind -t 5
```

Both options can be used together:

```bash
./mastermind -c 1234 -t 5
```

## Example Game

```text
Find the secret code to open the treasure chest!
Please enter a valid guess:

1234

---
Round 1
Well placed pieces: 2
Misplaced pieces: 1
---

5678

---
Round 2
Well placed pieces: 4
Misplaced pieces: 0
---

Oh no my treasure chest, you found the secret code!!
Congratulations! You did it!
```

## Project Structure

- **main.c:** Initializes the game and handles command-line arguments (`-c` and `-t`).
- **front.c:** Handles the game flow and displays messages.
- **extra.c:** Generates a random secret code.
- **mastermind.h:** Contains function prototypes.
- **Input and comparison source file:** Handles player input, validates guesses and compares them with the secret code.

## Technologies Used

- C programming language
- Standard C libraries (`stdlib.h`, `stdio.h`, `string.h`, `time.h`)
- Unix library (`unistd.h`)

## Author

Project developed as part of a C programming exercise.