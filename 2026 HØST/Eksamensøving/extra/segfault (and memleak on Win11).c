#include <stdlib.h>


int main() {
    while (true) {
        int* memory = malloc(10000000);
        memset(memory, 0x1, 10000000);
    }
    
    return EXIT_SUCCESS;
}