#include <stdio.h>

#define MAX_TRIES 3
#define PI 3.14159

/* Test identifiers, literals, operators, comments,
   arrays, strings, and control-flow keywords. */

int main(void) {
    int attempts = 0;
    unsigned int item_count = 25U;
    long account_id = 987654L;
    double temperature = -12.5e2;
    char marker = '\x41';
    char message[] = "Path: C:\\shop\\items\n";

    int prices[MAX_TRIES] = {10, 20, 30};
    int matrix[2][2] = {{1, 2}, {3, 4}};

    attempts++;
    item_count += 5;

    for (int i = 0; i < MAX_TRIES; i++) {
        if (prices[i] >= 20 && item_count != 0) {
            printf("%s: %d\n", message, prices[i]);
        } else {
            attempts--;
        }
    }

    /* Intentional lexer errors */
    int 4th_item = 7;             // Identifier starts with a digit
    double broken = 3.2.1;        // Malformed numeric literal
    char bad_char = 'XYZ';        // Invalid character literal
    char *bad_string = "unfinished;
    int strange = @;              // Unsupported character

    return 0;
}