/*
Write a C program that creates a new file called "numbers.txt" and writes the
numbers 1 through 30, each on its own line, into the file. Consult the attached
man pages for the necessary libc functions for help with syntax.
*/

#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>


// creat() = open() using these flags: O_CREAT|O_WRONLY|O_TRUNC

void writeCharacter(unsigned char character, unsigned char* buffer, unsigned int* index) {
    buffer[*index] = character;      // Insert the character into the current empty index
    ++(*index);                      // Move current unwritten index forward
}

void writeNumber(unsigned int number, unsigned char* buffer, unsigned int* index) {
    // Writes numbers (e.g: 1234) into the passed buffer as chars.
    // NOTE: NOT NULL TERMINATED !!

    // Set up
    enum { ZERO_CHARACTER_OFFSET = '0' };
    unsigned int remainder = number;

    // Determine digit length
    size_t digitAmount = 1;
    while (number >= 10) {
        number /= 10;
        ++digitAmount;
    }

    // Write the number into the buffer
    (*index) += (digitAmount - 1);  // Account for the empty index currently saved in `index`

    do {
        // Calculate current digit and remaining digits
        unsigned char digit = remainder % 10;
        remainder /= 10;

        // Write digit
        buffer[*index] = (unsigned char)(ZERO_CHARACTER_OFFSET + digit);

        // Move index backward as we write in reverse due to popping last digit when using % operator
        --(*index);                // Note: temporarily underflows to UINT_MAX on the last digit
    } while (remainder != 0);

    // Move index back to newest empty index
    (*index) += digitAmount + 1;   // + 1 accounts for the extra decrement on the final digit
}



int main() {
    // open() arguments
    const char* PATH = "numbers.txt";
    const int FLAGS = (
        O_CREAT  |  // O_CREAT  : Create the file if it doesn't exist.
        O_WRONLY |  // O_WRONLY : Only open with write access.
        O_TRUNC     // O_TRUNC  : Truncate any content to zero if the file already exists.
    );

    // Open "numbers.txt" if it exists, otherwise create it.
    unsigned int fileDescriptor = open(PATH, FLAGS, 0644);

    // Handle errors
    if (fileDescriptor == -1) {
        perror("Failed to open \"numbers.txt\"");
        return EXIT_FAILURE;
    }

    // Constants to construct the message (enum to make it compiletime)
    enum {
        START_NUMBER = 1,
        ITERATIONS = 30,
        MAX_INT_CHARACTERS = 11     // Max characters in a 32-bit signed int ("-2147483648")
    };

    // Calculate the size
    const size_t messageSize = (MAX_INT_CHARACTERS + sizeof(char)) * ITERATIONS;

    unsigned char buffer[messageSize];

    // Construct the message
    unsigned int bufferIndex = 0;
    for (int number = START_NUMBER; number < (START_NUMBER + ITERATIONS); ++number) {
        // Turn the sign into a string.
        if (number < 0) {
            writeCharacter('-', buffer, &bufferIndex);
        }

        // Remove sign from the actual number.
        unsigned int digits = abs(number);

        // Ensure that the current number is non-zero
        if (digits == 0) {
            writeCharacter('0', buffer, &bufferIndex);
        }

        // Write number if non-zero
        else {
            writeNumber(digits, buffer, &bufferIndex);
        }

        // Write newline character
        writeCharacter('\n', buffer, &bufferIndex);
    }

    // Write buffer to "numbers.txt", and log errors
    if (write(fileDescriptor, buffer, bufferIndex) == -1) {
        perror("Failed to write buffer into \"numbers.txt\"");
        close(fileDescriptor);
        return EXIT_FAILURE;
    }

    // Close "numbers.txt", and log errors
    if (close(fileDescriptor) == -1) {
        perror("Failed to close \"numbers.txt\"");

        return EXIT_FAILURE;
    }

    // Exit
    return EXIT_SUCCESS;
}