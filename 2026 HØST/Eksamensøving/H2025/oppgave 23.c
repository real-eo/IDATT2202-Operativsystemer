/*
Write a C program that takes (1) a numeric argument N and (2) a string argument
from the command line and prints the string N times to standard output.

Example usage and output:

    $ ./myprog 3 "String"
    StringStringString

*/

#include <stdlib.h>
#include <stdio.h>


int main(int argc, char* argv[]) {
    // Early return if argument count equals zero
    if (argc == 0)  return EXIT_SUCCESS;
    else if (argc < 2) {
        printf("ERROR: Both the amount of repeats and a string to repeat must be provided!\n");
        return EXIT_FAILURE;
    }

    // Get repeats
    int repeats = atoi(argv[1]);

    if (repeats < 1) {
        printf("ERROR: Number of repeats must be a natural number (positive non-zero integer)!\n");
        return EXIT_FAILURE;
    }

    // Get string
    char* string = argv[2];

    // Print
    for (int i = 0; i < repeats; ++i) {
        printf(string);
    }

    printf("\n");

    return EXIT_SUCCESS;
}